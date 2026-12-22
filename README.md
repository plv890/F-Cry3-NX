# F-Cry3-NX

Version v1.6a

An unofficial, non-commercial port of the Xbox 360 version of Far Cry 3 to the Nintendo Switch, made by static
recompilation with [ReXGlue](https://github.com/rexglue/rexglue-sdk) and drawn with a deko3d renderer. It is not an emulator.
Not affiliated with or endorsed by Ubisoft or Nintendo. Far Cry is a trademark of Ubisoft.

**The game disc files and the title update are not included.** You need your own copy of the game and its title update.

## Performance: run the console at maximum clocks

**Low FPS at stock clocks is expected, not a bug.** Please do not open issues about frame rate alone; see below.

This port needs an overclocked console. Set the CPU, GPU and RAM to the highest clocks your console runs stably,
using a homebrew overclocking tool (for example Horizon OC or sys-clk), for this title in every power mode:

| | Minimum | Tested on the owner's console |
|---|---|---|
| CPU | 2.0 GHz, preferably 2.2–2.3 GHz | 2091 MHz; 2295 MHz in a manual run |
| GPU | 1000 MHz | 1075 MHz |
| RAM | 3000 MHz (3 GHz) | 3000 MHz |

At about 1228 MHz on the GPU, four of four long test runs on the owner's console crashed or hung, while every run at
1075 MHz passed, so more GPU clock is not always better. Whether your console reaches these clocks depends on its
model and setup. Overclocking is at your own risk: it raises heat and battery drain.

Why the CPU matters most:

- The frame rate is limited mainly by how fast a single CPU core runs, not by the number of cores. On the Switch,
  the recompiled game code and the translation of the Xbox 360 GPU command stream (Xenos) into Switch draw calls both
  run on the CPU, largely as serial chains of work on a few threads. Every Switch has the same CPU cores, so a higher
  CPU clock is the main way to speed these threads up.
- The GPU often waits for the CPU thread that records its draw calls, and driving is the most CPU-bound case.
  Raising only the GPU clock, or lowering the resolution, gives little.
- Why not just use more cores? Some of the work already runs on worker threads, and splitting the main rendering
  thread into a two-stage pipeline is being tested. The game issues GPU commands in a strict order, each depending
  on the state left by the previous one, and it often waits for the GPU, so this work can be split into stages but
  not simply spread over all cores. The gain is not measured yet.
- CPU-side optimizations are ongoing. There is no promise of a fixed frame rate or a date.

**First visit stutter is expected.** The first time a location, effect or cutscene is seen, the console compiles
the shaders it needs, which causes stutter and FPS drops on that first pass. This cannot be avoided in the port. The
compiled shaders are saved to `switch/fc3-nx/cache/` on the SD card, so later visits run smoother. Do not delete that
folder unless you are asked to.

When you report a frame-rate problem together with a bug (a crash, a hang, a broken picture), include the clocks
your console was running at.

## Screenshots

Captured on a Switch on builds from 12 to 21 November 2026: the picture may differ. The overlay is Status Monitor.

![Beach](media/02-beach-ocean.jpg)

| | |
|---|---|
| ![Radio tower](media/01-radio-tower.jpg) | ![Jungle path](media/06-jungle-path.jpg) |
| ![Village cutscene](media/07-cutscene-village.jpg) | ![Cutscene](media/08-cutscene-dennis.jpg) |

![Candle scene](media/04-candle-tattoo.jpg)

## Download and install

Download from [F-Cry3-NX Releases](https://github.com/plv890/F-Cry3-NX/releases).
The package is named `F-Cry3-NX-v1.6a.zip`. Keep the documented `switch/fc3-nx/` SD paths unchanged.

**Far Cry 3 runs directly from an Xbox 360 ISO** (since v1.6) and includes a **native startup loading screen with built-in GitHub auto-updates** (since v1.6a). No need to extract the disc or transfer the full game directory.

1. Unzip `F-Cry3-NX-v1.6a.zip` and copy its `switch` folder to the SD card root.
2. Add just two files of your own beside `fc3.nro` — the intact Xbox 360 `.iso` (any `.iso` filename) and the original Title Update 5 package (`tu00000004_00000000`). Both must match Media ID `003B8D49` (Title ID `5553088C`, disc XEX version `0.0.0.4`). Neither is included.
3. Launch hbmenu in application mode (commonly by holding **R** while launching a game), then select Far Cry 3. Do not use Album/applet mode.

```text
sdmc:/switch/fc3-nx/
  fc3.nro
  fc3.toml
  fc3dk_shaders.dslib
  Far Cry 3 (Europe, Asia) (En,Pl,Ru).iso
  tu00000004_00000000
```

The port reads the ISO in place and prepares TU5 automatically on first launch (the TU5 package can also go in `update/`). Use storage that accepts files larger than 4 GiB for a single ISO (FAT32 cannot hold the full image as one file). Existing extracted `game_root/` installations and manually prepared `update/` folders still work; a valid ISO takes priority over `game_root/`.

### Built-in GitHub updates (v1.6a+)

- On startup, a Far Cry 3-styled loading screen appears (~0.2 s to first frame, following your Switch system language: English / Russian) and checks `plv890/F-Cry3-NX` releases in the background (exits in <1 ms offline / airplane mode).
- Hold **Y** during startup to open the update menu. When a newer release is available, press **A** to download, verify SHA-256, and install `fc3.nro` (and shaders only if changed) directly on the Switch.
- Your `fc3.toml` settings and game saves are never modified, and the previous `fc3.nro` is backed up as `fc3.nro.prev`.
- Both features can be toggled in `fc3.toml` (above `[input_p1]`): `fc3_loading_screen = true` and `fc3_check_updates = true`.

Full instructions and hashes: [INSTALL.md](INSTALL.md). Everyday use: [SWITCH-QUICK-GUIDE.md](SWITCH-QUICK-GUIDE.md). History: [CHANGELOG.md](CHANGELOG.md).

## Supported game

Only one edition is supported. The game and the title update must have the same Media ID.

| | |
|---|---|
| Title ID | `5553088C` |
| Media ID | `003B8D49` |
| `default.xex` version | 0.0.0.4 |
| Title update | Title Update 5 for Media ID `003B8D49` (required) |

Title Update 5 for Media ID `6F6EAD36` belongs to another edition and does not fit. Other editions: not verified.

## Status and known limitations

Owner reports the release setup has been tested on their console; no independent clean-install validation across other hardware.

- Booting, loading saves, open-world gameplay and cutscenes have been reported on one console.
- A full playthrough has not been independently verified. There is no guaranteed 30 FPS.
- Measurements on one overclocked console (CPU 2091 / GPU 1075 / RAM 3000 MHz) were around 24 FPS on foot and
  17–20 FPS while driving, with drops below 15. See [Performance](#performance-run-the-console-at-maximum-clocks).
  Other console models and firmwares have not been independently validated.
- Known bugs include lighting and texture glitches in some scenes.
- Music can be turned off by the game's own setting, available only in the main menu options.
- With the Xbox button layout, **Switch B confirms** and **Switch A cancels** in-game. The Switch system UI uses **A** to confirm.
- The release NRO and shader library match the installed binaries; full SHA-256 values are in [INSTALL.md](INSTALL.md).
- The supplied configuration matches the installed values except `log_network = "127.0.0.1:28771"`.
  Keep this nonempty: this build needs it for socket initialization. Loopback is not the owner's network destination;
  no listener or remote IP is required.
- The source in this repository is close to the released build but not identical to it.

## Contents

| Folder | What it is |
|---|---|
| `app/` | the port: hooks, configuration, renderer glue |
| `sdk/` | modified ReXGlue SDK with the Switch layer and the deko3d renderer |
| `shaders/` | shader translation tools |
| `patches/`, `mesa/` | changes to third-party code |
| `tools/` | build tools |
| `release/` | the SD card layout of the release |

## License and credits

GPL-3.0, see [LICENSE](LICENSE). Parts are under other licenses, see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
Based on [fc3-nx](https://github.com/barbaruiva25/fc3-nx) and the projects listed there.
