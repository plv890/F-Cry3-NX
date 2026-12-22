# Changelog

## v1.6 (2026-12-22)

- **Direct ISO support.** The port reads an intact Xbox 360 ISO (any `.iso` filename) placed beside `fc3.nro`, in
  place. Extracting the disc into `game_root/` is no longer needed. A valid ISO takes priority over `game_root/`;
  existing extracted installations still work. Keep one compatible ISO in the folder. A single ISO is larger than
  4 GiB, so it needs storage that accepts such files (FAT32 does not).
- **Automatic Title Update 5 preparation.** Put the original package `tu00000004_00000000` beside `fc3.nro` or in
  `update/`. On first launch the port writes `update/patch.dat`, `update/patch.fat` and `update/patch.source` (package
  name and size). If both patch files already exist without `patch.source`, they are kept and the package is skipped.
  `prepare_update.py` is now an optional legacy utility.
- Updated since 1.5: only `fc3.nro`. `fc3dk_shaders.dslib` and `fc3.toml` are the same as in 1.5.
- Tested: the console test loaded a save directly from the ISO with an existing TU5 folder. Automatic TU5 preparation
  on a clean SD card was **not** verified in that run.
- Source: the ISO reader is not yet in this repository's source tree; it is only in the release binary.

## v1.5 (2026-12-08)

Performance release for native 720p. Source of these changes is not yet in this repository.

- **Periodic stutters removed:** the full geometry-cache sweep every 128 frames was replaced with incremental
  per-frame sweeping and O(1) eviction, removing regular 18-25 ms hitches and improving menu input response.
- **CPU command and draw pipeline:** PM4 constant-bank updates vectorized with ARM64 NEON; fast linear dispatch path for
  indirect command buffers; single-pass NEON `XXH3` in the geometry cache, 3D-only confidence skipping for large static
  meshes (2D UI buffers are still checked every frame) and an extended dynamic-buffer bypass; cheaper texture upload
  checks and `RenderDk::Dibujar` hot-loop state/cvar handling.
- **GPU and memory bandwidth (no resolution drop):** `exp_adjust` scaling moved into the FXAA, HDR composite and
  13-tap bloom shaders, removing 4 full-screen 1280x704 copies per frame (about 2.1 ms GPU); 7e3 HDR colour targets
  switched to `RG11B10_Float` (4 B/px instead of 8) with hardware colour compression on large non-readback HDR
  targets; lighter stencil import passes.
- Release configuration: telemetry, stack profiling and frame dumps are off by default.
- Updated since 1.2: `fc3.nro`, `fc3dk_shaders.dslib` (3 post-process shaders) and `fc3.toml`. The 3 updated shaders
  compile once on first launch (about 0.5 s) and are cached on the SD card.

## v1.2 (2026-12-01)

- **Performance:** new `fc3_dk_frame_batch` (on in the release TOML) skips repeated ring-thread preparation for draws
  that reuse the previous draw's vertex layout and material: the manual vertex-fetch table is built once per layout,
  identical buffer bindings are not re-issued, and runs of shader/fetch constants are written in one loop.
- Measured: no regression in the owner's play test on a Switch; it may smooth FPS drops in static scenes (villages,
  interiors). The FPS/CPU gain has not been measured. Set `fc3_dk_frame_batch = false` to get the old path.
- Diagnostic: `fc3_dk_frame_family_period = N` logs the four costliest VS/PS pairs every N frames (0 = off).
- Includes all fixes of v1.1 (same shader library).

## v1.1 (2026-12-01)

Everything listed under v1.0.1 below (that version was never released separately), plus:

- **White screen when surfacing from water.** When the camera crosses the water surface, the above-water part of the
  picture turned white for 1-2 seconds. The cause is the surfacing haze (pixel shader 1319). It reads the water level
  from constant c72.x, and in about half of the frames that value arrives as garbage (about 0, sometimes NaN, seen in
  5 of 9 captured frames). Then its exponential fog term overflows. `fc3_dk_niebla_agua_c72 = true` (new, `dibujos.cpp`,
  PS 1319 only): when c72.x is not a number or more than 16 units away from the camera height, the last valid water
  level is used instead. In frames with a valid value nothing changes. HACK: where the garbage comes from (the game or
  the port) was not investigated; this spot is marked KNOWN SUSPECT for similar water and fog symptoms. Tested on a
  Switch on 1 December 2026: the white screen is gone and the haze is kept.
- **Known, not fully fixed:** small white specks can still appear at the water line when surfacing.

## v1.0.1 (2026-12-01, not released separately)

Fixes for caves. Status of each item is stated as tested on a Switch or not.

- **Cave water and the first-person weapon in caves.** The shader library `fc3dk_shaders.dslib` of 1.0.1 is the
  1.0.0 library plus 20 exact-match entries for vertex shaders 1.0.0 skipped (library "R5", SHA-256 `e241ae00…`).
  Tested on a Switch on 24 November 2026: cave water and weapon drawn, no texture flicker in the doctor's house
  cutscene. The library is built from the game's own shaders and is shipped only in the release package.
- **Black left (tattooed) hand in caves.** `fc3_dk_resueltas_prioridad = true` (new, `destinos.cpp`). The hand's
  material shader multiplies its colour by a small resolved texture (256x512) that the game resolves once and samples
  later. The resolve budget evicted it, after which it was read from guest memory, where resolves are not written
  back: zeros, a black hand. The same mechanism as the black arm of the opening cutscene (fixed in 1.0.0 by
  `fc3_dk_resueltas_fijas_kb`, which only covered it while all small resolves fitted in 64 MiB). Now sampling counts
  as use, and over that cap small resolves are evicted last. HACK: the faithful fix is to write evicted resolves back
  to guest memory. Tested on a Switch on 1 December 2026 (NRO 2e690507 + library e241ae00): hand normal in the
  cave, cave water and weapon drawn.
- `fc3_dk_sin_estencil_ps`: IDs 1288 and 2508 dropped, the list that was live when R5 was tested on the Switch. 1288 is a
  vertex shader's ID in every library, so this pixel-shader list never matched it. 2508 was dropped together with it
  in the tested settings; whether it is occupied in R5 was not re-checked.

Known open issues: distant black spots (impostor cards).
