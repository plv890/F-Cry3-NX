# F-Cry3-NX v1.6 quick guide

**Far Cry 3 now runs directly from an Xbox 360 ISO.** No need to extract the disc or transfer the full game directory.

1. Unzip `F-Cry3-NX-v1.6.zip` and copy its `switch` folder to the SD card root.
2. Add just two files of your own beside `fc3.nro` — the intact ISO (any `.iso` filename) and the original Title Update 5 package. Both must match Media ID `003B8D49` (Title ID `5553088C`, disc XEX version `0.0.0.4`). Neither is included.
3. Launch Far Cry 3 through hbmenu in full-memory application mode.

```text
sdmc:/switch/fc3-nx/
  fc3.nro
  fc3.toml
  fc3dk_shaders.dslib
  Far Cry 3 (Europe, Asia) (En,Pl,Ru).iso
  tu00000004_00000000
```

The port reads the ISO in place and prepares TU5 automatically on first launch. The TU5 package can also go in `update/`. Use storage that accepts files larger than 4 GiB for a single ISO. FAT32 cannot hold the full image as one file.

**Upgrading from v1.5?** Close the game and back up your saves. Only `fc3.nro` changed among the three port files. Existing extracted installations still work. A valid ISO takes priority over `game_root/`, and existing manually prepared TU5 files are kept.

## Created automatically

On a fresh installation with a matching TU5 package, the port adds these entries under `sdmc:/switch/fc3-nx/`.

```text
update/
  patch.dat
  patch.fat
  patch.source
cache/
```

`patch.source` records the package name and size. If both patch files already exist without this marker, the port preserves them and skips the package. The shader cache fills as you play.

Keep one compatible ISO in the folder. If the game fails to start, verify the transfer and the disc edition. Unpack outer ZIP or 7z archives before copying. Leave the ISO and TU5 package intact. The included legacy utility `prepare_update.py` is optional.

The console test loaded a save directly from the ISO with an existing TU5 folder. Automatic TU5 preparation on a clean SD card was not verified in that run.

## Launch and controls

1. Open hbmenu in **application mode with full memory**. A common method is to hold **R** while launching a game from
   the HOME menu and keep holding it until hbmenu appears.
2. Select Far Cry 3. Do not use Album/applet mode; it has insufficient memory. No forwarder is bundled or required.
3. With the Xbox button layout, **Switch B confirms** and **Switch A cancels** in-game. The Switch system UI instead
   uses **A** to confirm. Optional converted icons change prompts, not the physical mapping.

## Quick troubleshooting

- **Profile-login hang:** retain the supplied `log_network = "127.0.0.1:28771"` setting. This build needs a nonempty
  value for socket initialization. Loopback is not the owner's network destination; no listener or remote IP is needed.
  The release settings otherwise match the installed values.
- **No music:** enable it in the game's **main menu** options before loading a game. The music option is unavailable
  once a game is loaded.
- **Low frame rate:** set the console to maximum clocks for this title (CPU at least 2.0 GHz, preferably 2.2–2.3 GHz;
  GPU at least 1000 MHz; RAM 3000 MHz). The CPU clock matters most. Stutter on the first visit to a location is shader
  compilation; later visits use the saved `switch/fc3-nx/cache/`. See the Performance section of README.md.
- **Visual glitches:** lighting and texture issues remain in this release.
- **Replacing an older version:** close the game, back up your installation and saves, and keep the release's
  `fc3.nro`, `fc3dk_shaders.dslib` and `fc3.toml` together. Do not mix files from different builds.
