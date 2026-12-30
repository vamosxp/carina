<p align="center"><img src="docs/banner.webp" width="100%" alt="Carina: the Milky Way, turning slowly"></p>

<p align="center">
<img src="https://img.shields.io/badge/tried_on-webOS_5.6-8a7bd8" alt="Tried on webOS 5.6">
<img src="https://img.shields.io/badge/60-fps-5b6fd6" alt="60 frames a second">
<img src="https://img.shields.io/badge/licence-MIT-c58fb8" alt="MIT licence">
</p>

A Home for rooted LG TVs: a turning Milky Way behind panes of glass, drawn by the GPU at 60 frames a second.

![A tour: the dock, the rows of apps, Sources, Settings, the idle fade and one of LG's pictures](docs/tour.webp)

<p align="center"><a href="docs/tour.mp4">Watch it as a video</a></p>

- A dock you choose, with every other app in rows below it. Hold OK on a tile to move it.
- Your sources, with your own names and icons, on the Source button.
- The TV's picture, sound, power and other settings, on the Settings button.
- Weather, and what is popular on the streaming apps you have.
- Kind to an OLED: after a minute without a press, everything fades but the galaxy, dimmed.
- A screen saver of the galaxy or of LG's own pictures.

| Home | Sources | Settings |
|---|---|---|
| ![Home](docs/home.jpg) | ![Sources](docs/sources.jpg) | ![Settings](docs/settings.jpg) |

Tried on one TV: an LG CX with webOS 5.6. It needs root, [Homebrew Channel](https://www.webosbrew.org) and, to open on the Home button, Home Chooser.

## Install

Download the two `.ipk` files and `install.sh` from the [latest release](https://github.com/vamosxp/carina/releases/latest).

Copy the `.ipk` files to `/media/developer/temp` on the TV and `install.sh` to `/tmp`, then run `sh /tmp/install.sh` there as root. Choose Carina in Home Chooser.

A picture of your own for an app goes in `/var/lib/carina/cards/<app id>.png`.

### Build it yourself

With Python 3, clang and lld on a computer:

```sh
python3 tools/build.py clang ld.lld carina
python3 tools/pack.py carina .
```

The install script is `tools/install.sh`.

## What it changes on the TV

- It puts a key filter first in `com.webos.surfacemanager.keyFilters`, for the Source and Settings buttons. If Carina doesn't open, LG's own does.
- It links `/var/lib/webosbrew/init.d/50-carina`, which starts its service with the TV.
- With a screen saver chosen, it mounts its own over LG's until the TV restarts.
- When an app leaves the TV in FILMMAKER MODE, it puts your own picture mode back as you return to Home.
- It keeps your choices in `/var/lib/carina`.

Before removing it, run `node keyfilter.js off` in the app's `service` folder, then delete that link.

## How it is made

`app/` is the Home, in C with SDL2 and OpenGL ES. `service/` runs on the TV as root and answers only the TV itself, on port 8674. `overlay/` is what opens over a picture. `node test/run.js` runs the tests.

The TV asks TVmaze for shows and Open-Meteo for the weather at the place you set. See [THIRD-PARTY.md](THIRD-PARTY.md).

App names and logos in the pictures belong to their owners.

## Licence

MIT, see [LICENSE](LICENSE). The fonts keep their own.
