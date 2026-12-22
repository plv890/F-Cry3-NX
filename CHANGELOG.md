# Changelog

## v1.6a (2026-12-22)

- **Native startup loading screen (Far Cry 3 style):** procedural symmetric Rorschach deep-cyan backdrop, distressed `Russo One` + `PT Sans Narrow Bold` typography (SIL OFL 1.1, zero Ubisoft assets), automatic English/Russian system language detection, ~0.2 s time to first frame, seamless transition on first real game frame (`dibujados_ > 0`), and asynchronous GPU memory release (0 bytes residual, 0% FPS impact). Toggle via `fc3_loading_screen` in `fc3.toml`.
- **Built-in GitHub updater:** non-blocking background check against `plv890/F-Cry3-NX` releases (<1 ms offline via `nifm`), hold **Y** during startup to open the Far Cry 3-styled update dialog, circular progress indicator, native Switch TLS + hardware SHA-256 verification + `zlib` ZIP extraction, atomic `.prev` backup, never touches `fc3.toml` or saves, clean process exit after install. Toggle via `fc3_check_updates` in `fc3.toml`.

## v1.6 (2026-12-22)

- **Direct Xbox 360 ISO support:** reads intact `.iso` images directly in place without extracting `game_root/` (existing `game_root/` and `game_root.nxpack` setups remain supported; a valid ISO takes priority).
- **Automatic Title Update 5 preparation:** detects `tu00000004_00000000` beside `fc3.nro` or in `update/` and prepares `update/patch.dat` + `patch.fat` automatically on first launch while preserving existing manually prepared patch files.

## v1.5 (2026-12-09)

- **Major CPU & GPU optimization pack:** in-shader `exp_adjust` (shader library R5+N7 v2, 2,757 entries), HDR `R11G11B10F` path, NEON constant-bank & linear IB dispatch (`fc3_dk_pm4_opt2 = 5`), geometry trust cache with 2D UI protection (`nfsmw_dk_geometria_confianza = 6`, `fc3_dk_geo_confianza_min_kb = 4`), safe color-compression rules, clean zero-telemetry release `fc3.toml`, and `avcodec` lock safety (v1.5a).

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
