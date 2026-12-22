# F-Cry3-NX v1.6a quick guide

## Quick setup

1. Unzip `F-Cry3-NX-v1.6a.zip` and copy its `switch` folder to the SD card root.
2. Place your own intact Xbox 360 `.iso` (any `.iso` filename) and Title Update 5 (`tu00000004_00000000`) beside `fc3.nro` in `sdmc:/switch/fc3-nx/`. Both must match Media ID `003B8D49` (Title ID `5553088C`, XEX `0.0.0.4`).
3. Launch hbmenu in **full-memory application mode** (hold **R** while launching a game from HOME) and select Far Cry 3. Do not use Album/applet mode.

```text
sdmc:/switch/fc3-nx/
  fc3.nro
  fc3.toml
  fc3dk_shaders.dslib
  Far Cry 3 (Europe, Asia) (En,Pl,Ru).iso
  tu00000004_00000000
```

The port reads the ISO directly in place and prepares TU5 automatically into `update/` on first launch. Storage must support files larger than 4 GiB (FAT32 cannot hold a single 8+ GB ISO). Existing extracted `game_root/` folders still work.

## In-app updates (v1.6a+)

- Hold **Y** during the startup loading screen to open the **UPDATE** menu.
- If a newer release is found on GitHub, press **A** (`UPDATE`) to download, verify SHA-256, and install automatically, then press **A** (`EXIT`) and relaunch the game.
- Your `fc3.toml` and saves (`switch/fc3-nx/fc3/`) are never modified; the previous binary is kept as `fc3.nro.prev`.
- Offline / airplane mode adds zero startup delay (<1 ms check).

## Launch and controls

- In-game (Xbox layout): **Switch B confirms**, **Switch A cancels**.
- Startup update screen & Switch system UI: **Switch A confirms**, **Switch B cancels/continues**, **Hold Y** opens the update menu.

## Quick troubleshooting

- **Profile-login hang:** keep `log_network = "127.0.0.1:28771"` in `fc3.toml`.
- **No music:** enable it in the game's **main menu** options before loading a save.
- **Low frame rate:** overclock CPU (≥ 2.0 GHz, preferably 2.2–2.3 GHz), GPU (≥ 1000 MHz), and RAM (3000 MHz). First-visit stutter is shader compilation saved to `switch/fc3-nx/cache/`.
- **Disable loading screen or update checks:** set `fc3_loading_screen = false` or `fc3_check_updates = false` in `fc3.toml` above `[input_p1]`.
