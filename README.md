<!-- Improved compatibility of back to top link: See: https://github.com/othneildrew/Best-README-Template/pull/73 -->
<a name="readme-top"></a>
<!--
*** Thanks for checking out the Best-README-Template. If you have a suggestion
*** that would make this better, please fork the repo and create a pull request
*** or simply open an issue with the tag "enhancement".
*** Don't forget to give the project a star!
*** Thanks again! Now go create something AMAZING! :D
-->



<!-- PROJECT SHIELDS -->
<!--
*** I'm using markdown "reference style" links for readability.
*** Reference links are enclosed in brackets [ ] instead of parentheses ( ).
*** See the bottom of this document for the declaration of the reference variables
*** for contributors-url, forks-url, etc. This is an optional, concise syntax you may use.
*** https://www.markdownguide.org/basic-syntax/#reference-style-links
-->
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]



<!-- PROJECT LOGO -->
<br />
<div align="center">
  <a href="https://github.com/Grim-Squeaker/Camera-Trap">
    <img src="Images/Results/IMG_1488_DxO.jpg" alt="Logo" width="518" height="346">
  </a>

<h3 align="center">DSLR Camera Trap</h3>

  <p align="center">
    A low-cost PIR motion trigger for DSLR wildlife camera traps
    <br />
    <a href="https://github.com/Grim-Squeaker/Camera-Trap"><strong>Explore the docs »</strong></a>
    <br />
    <br />
    <a href="https://github.com/Grim-Squeaker/Camera-Trap">View Demo</a>
    ·
    <a href="https://github.com/Grim-Squeaker/Camera-Trap/issues">Report Bug</a>
    ·
    <a href="https://github.com/Grim-Squeaker/Camera-Trap/issues">Request Feature</a>
  </p>
</div>



<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-project">About The Project</a>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Parts</a></li>
        <li><a href="#installation">Construction</a></li>
      </ul>
    </li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#contributing">Contributing</a></li>
    <li><a href="#license">License</a></li>
  </ol>
</details>



<!-- ABOUT THE PROJECT -->
## About The Project

This is a collection of information to create camera trapping equipment. The goal is to create equipment that is cheap and easy to build to get more cameras out in the field(or woods, desert, mountains). I am putting this out into the world in the hopes we can improve equipment battery life, refine sensitivity, create new equipment and sensor types, and get more cool, high quality photos of wildlife. 

<p align="right">(<a href="#readme-top">back to top</a>)</p>



### Built With

* PlatformIO (Arduino framework)
* EasyEDA

<p align="right">(<a href="#readme-top">back to top</a>)</p>



<!-- GETTING STARTED -->
## Getting Started

My current version has 3D printed parts and a custom circuit board but you do not *need* those to get started. My first few versions were perf board in a larger weather resistant case. Use what is available and test it in the field to come up with what quality of life features you think are important.

### Parts

* Arduino Pro Mini 3.3v
* Pelican 1010 Micro Case
* 0.96 OLED
* KY-040 Rotary Encoder
* AM312 PIR Sensor
* 4N26 Optocoupler x 2
* Resistors
* 2.54mm Terminal Connectors
* 3 AA Battery holder

### Construction


### Building the Firmware

The firmware is a PlatformIO project in the `Camera-Trap` folder. Open it in VS Code with the PlatformIO extension, or from the command line:

```sh
cd Camera-Trap
pio run -t upload
pio device monitor   # optional, 9600 baud debug output
```

PlatformIO downloads all the libraries automatically. The original Arduino sketch is kept in `archive/` for reference.

### Using the Trigger

Turn the encoder to move through the menu and click to select. Click again to leave an edit page.

| Item | What it does |
| --- | --- |
| Shots | Number of photos taken per trigger (1-99) |
| Wait | Time between motion and the first photo |
| Gap | Time between photos, also a cooldown after the last one |
| Sensor | Turns the light sensor on or off |
| Night | With the sensor on, ON only shoots in the dark and OFF only in daylight |
| Light | Light sensor cutoff. The edit page shows the live reading so you can calibrate it on site |
| &lt;Focus&gt; | Holds a half press for 1 second to test the camera's focus/wake line |
| &lt;Test&gt; | Fires the camera once using the current settings |
| &lt;Start&gt; | Turns off the display and sleeps until the PIR sees motion |

Settings are saved and survive a battery change. If the menu is left alone for 2 minutes the trap starts on its own. Press the encoder button while the trap is running to get back to the menu.

The onboard LED blinks for the first 30 seconds after power on while the PIR settles. The trap won't fire during that time.

### Equipment


<p align="right">(<a href="#readme-top">back to top</a>)</p>




<!-- ROADMAP -->
## Roadmap

- [ ] PIR Camera Trigger
- [ ] DSLR Camera Housing
- [ ] Flash Housing

See the [open issues](https://github.com/Grim-Squeaker/Camera-Trap/issues) for a full list of proposed features (and known issues).

<p align="right">(<a href="#readme-top">back to top</a>)</p>



<!-- CONTRIBUTING -->
## Contributing

Contributions are what make the open source community such an amazing place to learn, inspire, and create. Any contributions you make are **greatly appreciated**.

If you have a suggestion that would make this better, please fork the repo and create a pull request. You can also simply open an issue with the tag "enhancement".
Don't forget to give the project a star! Thanks again!

1. Fork the Project
2. Create your Feature Branch (`git checkout -b feature/AmazingFeature`)
3. Commit your Changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the Branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

<p align="right">(<a href="#readme-top">back to top</a>)</p>



<!-- LICENSE -->
## License

Distributed under the GNU GPLv3. See `LICENSE` for more information.

<p align="right">(<a href="#readme-top">back to top</a>)</p>



<!-- CONTACT -->
<!--
## Contact

Your Name - [@twitter_handle](https://twitter.com/twitter_handle) - email@email_client.com

Project Link: [https://github.com/Grim-Squeaker/Camera-Trap](https://github.com/Grim-Squeaker/Camera-Trap)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

-->

<!-- ACKNOWLEDGMENTS -->
<!--
## Acknowledgments

* []()
* []()
* []()

<p align="right">(<a href="#readme-top">back to top</a>)</p>
-->



<!-- MARKDOWN LINKS & IMAGES -->
<!-- https://www.markdownguide.org/basic-syntax/#reference-style-links -->
[contributors-shield]: https://img.shields.io/github/contributors/Grim-Squeaker/Camera-Trap.svg?style=for-the-badge
[contributors-url]: https://github.com/Grim-Squeaker/Camera-Trap/graphs/contributors
[forks-shield]: https://img.shields.io/github/forks/Grim-Squeaker/Camera-Trap.svg?style=for-the-badge
[forks-url]: https://github.com/Grim-Squeaker/Camera-Trap/network/members
[stars-shield]: https://img.shields.io/github/stars/Grim-Squeaker/Camera-Trap.svg?style=for-the-badge
[stars-url]: https://github.com/Grim-Squeaker/Camera-Trap/stargazers
[issues-shield]: https://img.shields.io/github/issues/Grim-Squeaker/Camera-Trap.svg?style=for-the-badge
[issues-url]: https://github.com/Grim-Squeaker/Camera-Trap/issues
[license-shield]: https://img.shields.io/github/license/Grim-Squeaker/Camera-Trap.svg?style=for-the-badge
[license-url]: https://github.com/Grim-Squeaker/Camera-Trap/blob/main/LICENSE

