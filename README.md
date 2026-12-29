# Carina

A Home for rooted LG TVs: a turning Milky Way behind panes of glass, drawn by the GPU at 60 frames a second.

- A dock you choose, with every other app in rows below it. Hold OK on a tile to move it.
- Your sources, with your own names and icons, on the Source button.
- The TV's picture, sound, power and other settings, on the Settings button.
- Weather, and what is popular on the streaming apps you have.
- A screen saver of the galaxy or of LG's own pictures.

Tried on one TV: an LG CX with webOS 5.6. It needs root, [Homebrew Channel](https://www.webosbrew.org) and, to open on the Home button, Home Chooser.

## Install

Build it on a computer with Python 3, clang and lld:

```sh
python3 tools/build.py clang ld.lld carina
python3 tools/pack.py carina .
```

Copy the two `.ipk` files to `/media/developer/temp` on the TV and `tools/install.sh` to `/tmp`, then run `sh /tmp/install.sh` there as root. Choose Carina in Home Chooser.

A picture of your own for an app goes in `/var/lib/carina/cards/<app id>.png`.

## What it changes on the TV

- It puts a key filter first in `com.webos.surfacemanager.keyFilters`, for the Source and Settings buttons. If Carina doesn't open, LG's own does.
- It links `/var/lib/webosbrew/init.d/50-carina`, which starts its service with the TV.
- With a screen saver chosen, it mounts its own over LG's until the TV restarts.
- It keeps your choices in `/var/lib/carina`.

Before removing it, run `node keyfilter.js off` in the app's `service` folder, then delete that link.

## How it is made

`app/` is the Home, in C with SDL2 and OpenGL ES. `service/` runs on the TV as root and answers only the TV itself, on port 8674. `overlay/` is what opens over a picture. `node test/run.js` runs the tests.

The TV asks TVmaze for shows and Open-Meteo for the weather at the place you set. See [THIRD-PARTY.md](THIRD-PARTY.md).

## Licence

MIT, see [LICENSE](LICENSE). The fonts keep their own.
