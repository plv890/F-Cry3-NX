# F-Cry3-NX v1.6 installation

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

## Supported game and required update

This port is built for one `default.xex`. The game and the title update must both have Media ID `003B8D49`.
An ISO filename alone does not establish compatibility.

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

Use a Switch configured to run homebrew. Launch **hbmenu in application mode with full memory**: commonly, hold **R**
while launching a game from HOME and keep holding it until hbmenu opens. Then select Far Cry 3.
Do not launch through Album/applet mode, which has insufficient memory. No HOME forwarder is bundled or required.

## Configuration and everyday use

- Keep `fc3.nro`, `fc3dk_shaders.dslib` and `fc3.toml` from the same release together.
- The supplied configuration matches the installed values except `log_network = "127.0.0.1:28771"`.
  **Leave this value nonempty**: this build uses it for socket initialization. Clearing it can cause a profile-login
  hang. This loopback address is not the owner's network destination. You do not need a logging listener or remote IP.
- With the Xbox layout, **Switch B confirms** and **Switch A cancels** in-game; the Switch system UI uses **A** to confirm.
- No music? Enable music in the game's **main menu** options, before loading a game. That option is unavailable once a game is loaded.
- Run the console at maximum clocks for this title: CPU at least 2.0 GHz (preferably 2.2–2.3 GHz), GPU at least
  1000 MHz, RAM 3000 MHz. The frame rate is limited mostly by CPU clock speed. The first visit to a location stutters
  while shaders compile; they are saved in `switch/fc3-nx/cache/`. Details: the Performance section of
  [README.md](README.md). Lighting and texture glitches remain possible.

See [SWITCH-QUICK-GUIDE.md](SWITCH-QUICK-GUIDE.md) for a short usage and troubleshooting reference.

## Port files (SHA-256)

```text
902bbb06583cd8764c469f2abc99093690be66c0042872ed66478a49a7045cc6  switch/fc3-nx/fc3.nro
fc65acd83031c6a7267a471febd7007ab5041d1f2a3408b1345577322297826e  switch/fc3-nx/fc3.toml
10fb2ce9ad8425ddc6a283ba40953fd9bb24667e4c031ec48ef8ba0f1c3445d1  switch/fc3-nx/fc3dk_shaders.dslib
```
