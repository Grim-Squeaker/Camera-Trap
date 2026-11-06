#include <Arduino.h>
#include <Wire.h>
#include <EEPROM.h>
#include <TimerOne.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ClickEncoder.h>
#include "LowPower.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Forward declarations (required in .cpp since Arduino's .ino auto-prototypes aren't applied)
void Main_Menu();
void displayEditPage();
void formatValue(int item, char *buf, size_t len);
int readRotaryEncoder();
void handleTurn(int dir);
void handleClick();
void timerIsr();
void arm();
void disarm();
bool warmUpPir();
void sleepUntilWake();
bool CheckLighting();
void TriggerCamera();
void TestHalfPress();
void loadSettings();
void saveSettings();
void haltWithError();

//Pins
const int OnBoardLedPin = 13;
const int WakeUpPin = 3;          // PIR output (PD3 / PCINT19)
const int CameraTriggerPin = 9;
const int CameraHalfPressPin = 8;
const int PhotoresistorPin = A3;
const int EncoderDtPin = A1;
const int EncoderClkPin = A2;
const int EncoderSwPin = A0;      // Encoder button (PC0 / PCINT8), active LOW

//Setting limits
const int MaxShots = 99;
const int DelayStep = 500;        // ms per encoder click
const int MaxDelay = 30000;       // ms, keeps values well inside int range
const int LightStep = 10;
const int MaxLightCutoff = 1020;
const unsigned long MenuTimeout = 120000UL;   // Auto-start after 2 minutes idle in the menu
const unsigned long PirWarmupMs = 30000UL;    // PIR randomly triggers for ~30s after power on
const unsigned long LightRefreshMs = 250;
const int WakeHoldMs = 200;       // Minimum half press before the first shot

enum MenuItem {ItemShots, ItemDelay, ItemGap, ItemSensor, ItemNight, ItemLight, ItemFocus, ItemTest, ItemStart, MenuSize};
const char* const mainMenu[MenuSize] = {"Shots:", "Wait:", "Gap:", "Sensor:", "Night:", "Light:", "<Focus>", "<Test>", "<Start>"};
/*
Shots  - Number of photos taken once awake before retriggered
Wait   - Extra time half press is held before the first photo. Gives a sleeping camera time to wake
Gap    - Time between photos (also acts as a cooldown after the last one)
Sensor - Turns light sensor on or off
Night  - If light sensor is on, determines if the camera should trigger in light or dark conditions
Light  - Light sensor cutoff. The edit page shows the live sensor reading for calibration
<Focus> - Holds half press for a second to test the focus/wake line
<Test> - Triggers Camera
<Start> - Turns off display and enters sleep mode until the PIR triggers.
          Press the encoder button while sleeping to return to the menu.
*/
const int VisibleRows = 3;        // Rows below the title at text size 2

//Settings saved to EEPROM
struct Settings {
  uint8_t magic;
  int numShots;
  int stDelay;
  int btwDelay;
  bool lightSen;
  bool nightOnly;
  int lightCutoffNum;
};
const uint8_t SettingsMagic = 0xC7;   // Change if the Settings layout changes
const int SettingsAddress = 0;
Settings settings = {SettingsMagic, 1, 0, 2000, false, false, 200};

//Menu state
int menuItem = 0;
int editItem = -1;                // Item being edited, -1 when on the main menu
bool refreshDisplay = true;
bool armed = false;
unsigned long lastInputTime = 0;
unsigned long lastLightRefresh = 0;

volatile bool isTriggered = false;
volatile bool buttonWake = false;

ClickEncoder *encoder;
int16_t last, value;

void setup() {
  Serial.begin(9600);

  pinMode(WakeUpPin, INPUT);
  pinMode(CameraTriggerPin, OUTPUT);
  pinMode(CameraHalfPressPin, OUTPUT);
  pinMode(OnBoardLedPin, OUTPUT);
  digitalWrite(CameraTriggerPin, LOW);
  digitalWrite(CameraHalfPressPin, LOW);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    haltWithError();
  }

  loadSettings();

  encoder = new ClickEncoder(EncoderDtPin, EncoderClkPin, EncoderSwPin);
  encoder->setAccelerationEnabled(false);
  encoder->setDoubleClickEnabled(false);  // Report clicks immediately
  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  display.display();
  delay(2000); // Pause for 2 seconds
  display.clearDisplay();
  display.setTextWrap(false);
  display.display();

  Timer1.initialize(1000);
  Timer1.attachInterrupt(timerIsr);
  last = encoder->getValue();
  lastInputTime = millis();
}

void loop() {
  if(!armed){
    int dir = readRotaryEncoder();
    if(dir != 0){
      handleTurn(dir);
    }
    if(encoder->getButton() == ClickEncoder::Clicked){
      handleClick();
    }
    if(armed){
      return;
    }

    if(editItem == ItemLight && millis() - lastLightRefresh > LightRefreshMs){
      refreshDisplay = true;
    }
    if(refreshDisplay){
      refreshDisplay = false;
      if(editItem < 0){
        Main_Menu();
      }
      else{
        displayEditPage();
      }
    }

    if(millis() - lastInputTime > MenuTimeout){
      arm();  // Don't drain the batteries if the trap is left on the menu
    }
  }
  else{
    if(!warmUpPir()){
      disarm();
      return;
    }
    if(!isTriggered && !buttonWake){
      sleepUntilWake();
    }
    if(buttonWake){
      buttonWake = false;
      if(digitalRead(EncoderSwPin) == LOW){
        disarm();
        return;
      }
    }
    if(isTriggered){
      isTriggered = false;
      if(digitalRead(WakeUpPin) == HIGH && CheckLighting()){
        TriggerCamera();
      }
    }
  }
}

void Main_Menu(){
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.println(F("Main Menu"));

  // Keep the selected item in view, scrolling the list as needed
  int first = constrain(menuItem - 1, 0, MenuSize - VisibleRows);
  char valueBuf[8];
  for(int i = first; i < first + VisibleRows; i++){
    if(i == menuItem){
      display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
    }
    else{
      display.setTextColor(SSD1306_WHITE);
    }
    formatValue(i, valueBuf, sizeof(valueBuf));
    display.print(mainMenu[i]);
    display.println(valueBuf);
  }
  display.display();
}

void displayEditPage()
{
  char valueBuf[8];
  formatValue(editItem, valueBuf, sizeof(valueBuf));
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println(mainMenu[editItem]);
  display.setTextSize(3);
  display.println(valueBuf);
  display.setTextSize(2);
  if(editItem == ItemLight){
    display.print(F("Now:"));
    display.println(analogRead(PhotoresistorPin));
    lastLightRefresh = millis();
  }
  display.display();
}

void formatValue(int item, char *buf, size_t len){
  switch(item){
    case ItemShots:
      snprintf(buf, len, "%d", settings.numShots);
      break;
    case ItemDelay:
    case ItemGap: {
      int ms = (item == ItemDelay) ? settings.stDelay : settings.btwDelay;
      snprintf(buf, len, "%d.%ds", ms / 1000, (ms % 1000) / 100);
      break;
    }
    case ItemSensor:
      snprintf(buf, len, "%s", settings.lightSen ? "ON" : "OFF");
      break;
    case ItemNight:
      snprintf(buf, len, "%s", settings.nightOnly ? "ON" : "OFF");
      break;
    case ItemLight:
      snprintf(buf, len, "%d", settings.lightCutoffNum);
      break;
    default:
      buf[0] = '\0';
      break;
  }
}

void handleTurn(int dir){
  lastInputTime = millis();
  refreshDisplay = true;
  switch(editItem){
    case -1:
      menuItem = constrain(menuItem + dir, 0, MenuSize - 1);
      break;
    case ItemShots:
      settings.numShots = constrain(settings.numShots + dir, 1, MaxShots);
      break;
    case ItemDelay:
      settings.stDelay = constrain(settings.stDelay + dir * DelayStep, 0, MaxDelay);
      break;
    case ItemGap:
      settings.btwDelay = constrain(settings.btwDelay + dir * DelayStep, 0, MaxDelay);
      break;
    case ItemLight:
      settings.lightCutoffNum = constrain(settings.lightCutoffNum + dir * LightStep, 0, MaxLightCutoff);
      break;
  }
}

void handleClick(){
  lastInputTime = millis();
  refreshDisplay = true;
  if(editItem >= 0){
    editItem = -1;
    saveSettings();
    return;
  }
  switch(menuItem){
    case ItemShots:
    case ItemDelay:
    case ItemGap:
    case ItemLight:
      editItem = menuItem;
      break;
    case ItemSensor:
      settings.lightSen = !settings.lightSen;
      saveSettings();
      break;
    case ItemNight:
      settings.nightOnly = !settings.nightOnly;
      saveSettings();
      break;
    case ItemFocus:
      TestHalfPress();
      break;
    case ItemTest:
      TriggerCamera();
      break;
    case ItemStart:
      arm();
      break;
  }
}

void timerIsr() {
  encoder->service();
}

// Returns +1, -1, or 0 for no movement
int readRotaryEncoder()
{
  value += encoder->getValue();
  if (value/2 < last) {
    last = value/2;
    delay(150);
    return -1;
  }else if (value/2 >last) {
    last = value/2;
    delay(150);
    return 1;
  }
  return 0;
}

void arm(){
  saveSettings();
  editItem = -1;
  menuItem = 0;
  display.clearDisplay();
  display.display();
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  isTriggered = false;
  buttonWake = false;
  armed = true;
  Serial.println(F("Armed"));
}

void disarm(){
  // Wait for the wake press to finish so it isn't read as a menu click
  while(digitalRead(EncoderSwPin) == LOW){
    delay(10);
  }
  delay(50);
  encoder->getButton();
  last = value/2;

  display.ssd1306_command(SSD1306_DISPLAYON);
  armed = false;
  refreshDisplay = true;
  lastInputTime = millis();
  Serial.println(F("Disarmed"));
}

// Blinks the LED until the PIR has had time to settle after power on.
// Returns false if the button is pressed to go back to the menu.
bool warmUpPir(){
  bool ledOn = false;
  while(millis() < PirWarmupMs){
    if(digitalRead(EncoderSwPin) == LOW){
      digitalWrite(OnBoardLedPin, LOW);
      return false;
    }
    ledOn = !ledOn;
    digitalWrite(OnBoardLedPin, ledOn);
    delay(500);
  }
  digitalWrite(OnBoardLedPin, LOW);
  return true;
}

// PIR and encoder button both use pin change interrupts, which the datasheet
// guarantees will wake the chip from power down (INT1 edge modes are not).
ISR(PCINT2_vect){
  if(digitalRead(WakeUpPin) == HIGH){
    isTriggered = true;
  }
}

ISR(PCINT1_vect){
  if(digitalRead(EncoderSwPin) == LOW){
    buttonWake = true;
  }
}

void sleepUntilWake(){
  Serial.println(F("Going To Sleep"));
  Serial.flush();

  PCMSK2 |= bit(PCINT19);           // D3, PIR
  PCMSK1 |= bit(PCINT8);            // A0, encoder button
  PCIFR = bit(PCIF2) | bit(PCIF1);  // Clear stale edges from while awake
  PCICR |= bit(PCIE2) | bit(PCIE1);

  if(!isTriggered && !buttonWake){
    LowPower.powerDown(SLEEP_FOREVER, ADC_OFF, BOD_OFF);
  }

  PCICR &= ~(bit(PCIE2) | bit(PCIE1));
}

// Returns true if the light sensor allows a photo right now
bool CheckLighting(){
  if(!settings.lightSen){
    return true;
  }
  analogRead(PhotoresistorPin);     // First read after the ADC wakes can be off
  int PRvalue = analogRead(PhotoresistorPin);
  if(settings.nightOnly){
    return PRvalue < settings.lightCutoffNum;
  }
  return PRvalue > settings.lightCutoffNum;
}

void TriggerCamera(){
    Serial.println(F("CameraTriggered"));
    // Hold half press through the whole burst like a finger would. Releasing it
    // before the shutter lets a sleeping camera miss the first shot while it wakes.
    digitalWrite(CameraHalfPressPin, HIGH);
    delay(WakeHoldMs);
    delay(settings.stDelay);
    for(int i = 0; i < settings.numShots; i++){
      digitalWrite(CameraTriggerPin, HIGH);
      digitalWrite(OnBoardLedPin, HIGH);
      delay(500);
      digitalWrite(CameraTriggerPin, LOW);
      digitalWrite(OnBoardLedPin, LOW);
      if(i < settings.numShots - 1){
        delay(settings.btwDelay);
      }
    }
    digitalWrite(CameraHalfPressPin, LOW);
    delay(settings.btwDelay);   // Cooldown before the trap can retrigger
 }

// Half press only, held long enough to see the camera wake and focus
void TestHalfPress(){
    Serial.println(F("HalfPressTest"));
    digitalWrite(CameraHalfPressPin, HIGH);
    digitalWrite(OnBoardLedPin, HIGH);
    delay(1000);
    digitalWrite(CameraHalfPressPin, LOW);
    digitalWrite(OnBoardLedPin, LOW);
 }

void loadSettings(){
  Settings saved;
  EEPROM.get(SettingsAddress, saved);
  if(saved.magic != SettingsMagic){
    return;   // Blank or old EEPROM, keep defaults
  }
  saved.numShots = constrain(saved.numShots, 1, MaxShots);
  saved.stDelay = constrain(saved.stDelay, 0, MaxDelay);
  saved.btwDelay = constrain(saved.btwDelay, 0, MaxDelay);
  saved.lightCutoffNum = constrain(saved.lightCutoffNum, 0, MaxLightCutoff);
  settings = saved;
}

void saveSettings(){
  EEPROM.put(SettingsAddress, settings);  // Only writes bytes that changed
}

// Display failed to start (bad wiring or out of RAM). Blink fast forever.
void haltWithError(){
  for(;;){
    digitalWrite(OnBoardLedPin, HIGH);
    delay(100);
    digitalWrite(OnBoardLedPin, LOW);
    delay(100);
  }
}
