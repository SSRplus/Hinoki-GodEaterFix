# PS Vita interface sounds and home music

These AAC (`.m4a`) files are real PS Vita audio, converted from the OGG files in the
[`audio/` directory of `krnelpan1c/Nouveau-Vita`](https://github.com/krnelpan1c/Nouveau-Vita).
That project credits the audio to the PlayStation Vita system; the original audio remains the
property of Sony Interactive Entertainment.

Files used by Hinoki:

- `menu-music.m4a` — real PS Vita home BGM (fallback when firmware `pd0/data/systembgm/home.at9`
  or a theme's BGM is unavailable)
- `item-tap.m4a` — bubble / item tap
- `launch-app.m4a` — game launch
- `icon-spin.m4a` — bubble opening / icon spin
- `edit-mode.m4a` — entering layout edit mode
- `exit-edit-mode.m4a` — leaving layout edit mode
- `page-swipe.m4a` — page change
- `return-home.m4a` — returning home / closing LiveArea

Bundled into the app by `vita3k/ios/ios_bundle.cmake`. No synthesizer is used for these sounds.
