# F-Cry3-NX v1.6a installation

**Far Cry 3 runs directly from an Xbox 360 ISO** and includes a **built-in GitHub updater** on the startup screen. No need to extract the disc or transfer the full game directory.

1. Unzip `F-Cry3-NX-v1.6a.zip` from [F-Cry3-NX Releases](https://github.com/plv890/F-Cry3-NX/releases) and copy its `switch` folder to the SD card root.
2. Add just two files of your own beside `fc3.nro` — the intact ISO (any `.iso` filename) and the original Title Update 5 package. Both must match Media ID `003B8D49` (Title ID `5553088C`, disc XEX version `0.0.0.4`). Neither is included.
3. Launch Far Cry 3 through hbmenu in full-memory application mode (commonly by holding **R** while launching a game from HOME). Do not use Album/applet mode.

```text
sdmc:/switch/fc3-nx/
  fc3.nro
  fc3.toml
  fc3dk_shaders.dslib
  Far Cry 3 (Europe, Asia) (En,Pl,Ru).iso
  tu00000004_00000000
```

The port reads the ISO in place and prepares TU5 automatically on first launch. The TU5 package can also go in `update/`. Use storage that accepts files larger than 4 GiB for a single ISO (FAT32 cannot hold the full image as one file).

**Upgrading from v1.5 or v1.6?** Close the game and back up your saves. Only `fc3.nro` changed among the three port files (`fc3.toml` and `fc3dk_shaders.dslib` are unchanged). Existing extracted `game_root/` installations still work; a valid ISO takes priority over `game_root/`, and existing manually prepared TU5 files are kept. Starting with v1.6a, future updates can be installed directly from the startup screen.

## Built-in startup screen & GitHub updates

- On startup, a Far Cry 3-styled loading screen appears (~0.2 s to first frame) in English or Russian based on your Switch system language and checks `plv890/F-Cry3-NX` releases in the background (<1 ms offline).
- Hold **Y** during startup to open the update dialog.
- When a new version is available, press **A** to download with a circular progress indicator, verify SHA-256 checksums, and install `fc3.nro` (and `fc3dk_shaders.dslib` only if changed). The previous NRO is saved as `fc3.nro.prev`.
- **Your `fc3.toml` and game saves are never modified.** After installation, press **A** (`EXIT`) to close cleanly and relaunch the game.
- Optional config keys in `fc3.toml` (place **above** `[input_p1]`): `fc3_loading_screen = true`, `fc3_check_updates = true`.

## Created automatically

On a fresh installation with a matching TU5 package, the port adds these entries under `sdmc:/switch/fc3-nx/`:

```text
update/
  patch.dat
  patch.fat
  patch.source
cache/
```

`patch.source` records the package name and size. If both patch files already exist without this marker, the port preserves them and skips the package. The shader cache fills as you play.

Keep one compatible ISO in the folder. Unpack outer ZIP or 7z archives before copying. Leave the ISO and TU5 package intact. The included legacy utility `prepare_update.py` is optional.

## Supported game and required update

This port is built for one `default.xex`. The game and the title update must both have Media ID `003B8D49`. An ISO filename alone does not establish compatibility.

| | |
|---|---|
| Game | Far Cry 3, Xbox 360, disc "Europe, Asia (En,Pl,Ru)" |
| Title ID | `5553088C` |
| Media ID | `003B8D49` |
| `default.xex` version | 0.0.0.4 |
| `default.xex` SHA-256 | `f9c08098c7e435f89899955045608f727c0d1bea13e4de84e06b93cd729539df` |
| Title update | Title Update 5, file `tu00000004_00000000`, 7,712,768 bytes |
| Title update SHA-256 | `367a9caae9b3957aec1bb7258b62ecaaf0efbf3230fd4749bbee2ba156d80c09` |

Title Update 5 for Media ID `6F6EAD36` belongs to another edition and does not fit. Other editions are not verified.

## Configuration and everyday use

- Keep `fc3.nro`, `fc3dk_shaders.dslib`, and `fc3.toml` from the same release together.
- Retain `log_network = "127.0.0.1:28771"` in `fc3.toml` (needed for socket initialization; no listener or remote IP is required).
- With the Xbox layout, **Switch B confirms** and **Switch A cancels** in-game; the Switch system UI and update screen use **A** to confirm and **B** to cancel.
- No music? Enable music in the game's **main menu** options before loading a game.
- Run the console at maximum stable clocks for this title (CPU ≥ 2.0 GHz, preferably 2.2–2.3 GHz; GPU ≥ 1000 MHz; RAM 3000 MHz). See [README.md](README.md).

## Port files (SHA-256)

```text
63aacfb16ede0009d4ed7ff0507dd55ff95001a4a62fff719df54feb4834e468  switch/fc3-nx/fc3.nro
fc65acd83031c6a7267a471febd7007ab5041d1f2a3408b1345577322297826e  switch/fc3-nx/fc3.toml
10fb2ce9ad8425ddc6a283ba40953fd9bb24667e4c031ec48ef8ba0f1c3445d1  switch/fc3-nx/fc3dk_shaders.dslib
```
