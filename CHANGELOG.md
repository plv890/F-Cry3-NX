# Changelog

## v1.0.1 (2026-12-01)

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

Known open issues: white flash when surfacing from cave water; distant black spots (impostor cards).
