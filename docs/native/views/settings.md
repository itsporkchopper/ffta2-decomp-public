# Settings screen and device glyphs

Phase 9 of `docs/superpowers/specs/2026-12-01-onescreen-ui-design.md`
("Gameplay options", "Left to the builder"). Lines are this branch's.

## What the AppKit panel does (the behaviour kept)

- **Opening.** F1 or Command+, (`settings_hotkey`, display_sdl.c:689-692)
  when the window has app settings (`display_frame`, :831). Before it
  opens the frame loop releases held keys, X/Y and touch (:832-836).
- **Pausing.** `run_gameplay_options` (:694-717) runs its own event loop
  inside `display_frame`, so `on_vblank` does not return and the game does
  not step while the panel is up. Sound is held with
  `audio_set_fast_forward(1)` (:698), which drops queued samples
  (audio_sdl.c `audio_set_fast_forward`). Escape or the hotkey closes it;
  a window close quits. On closing it restores fast-forward, flushes key
  and mouse events, restarts frame pacing (:712-716), and the caller
  ignores gamepad buttons still held (`blocked_gamepad`, :839).
- **Saving, not applying.** On opening it rereads Settings.plist
  (`app_load_gameplay_settings`, gameplay_overlay.m:181). Each checkbox
  calls `app_save_gameplay_option` (gameplay_overlay.m:35); on failure it
  shows the saved state again and "Could not save Settings.plist."
  (:36-40), else "Saved. Reopen the app to apply changes." (:42). Options
  are installed once at boot (`gameplay_apply_options`, main.c:721-722),
  so nothing changes in the running game. Checkboxes show the saved
  preference over the build default without this launch's switches
  (`gameplay_resolve_options(saved, {0})`, :84); a switch on the command
  line is marked "CLI override on/off" (:117).

## The in-kit screen

`port/ui/settings.[ch]`. In `--screens wide` with the kit loaded the
same hotkey runs `run_settings_screen` (display_sdl.c:786-811) instead of
the panel (:837-838); `--screens ds` and `one`, or a ROM whose font did
not load, keep the AppKit panel.

- It is a loop in the same place as the panel's, with the same steps:
  rereads Settings.plist (:788), holds sound (:791), Escape or the hotkey
  close it (as B), a window close quits, and the closing steps are the
  panel's (:805-809). The caller's key release and gamepad block are
  shared (:832-839). Each wait handles every queued event before the
  next present, and key repeats count only for the D-pad
  (`settings_event`, :747-784), so holding A does not rewrite
  Settings.plist. It writes no game memory: its only output is
  `app_save_gameplay_option` (`settings_save`, :725-728).
- While it runs only the canvas is presented (`present_settings`,
  :730-744): the screen over the last view's canvas, dimmed; panels and
  bands are opaque, so the paused view shows only in the gutters
  (`ui_settings_refresh`, ui.c). The 3D room is not re-rendered while
  paused, so a battle shows its backdrop colour there.
- Not established by a run: the window loop is interactive, so its
  pause, sound and flush steps are checked by reading the code against
  the panel's, not by a test. The headless hook below runs the same
  model, drawing and pointer routing.
- Layout (640x360, the frame of spec section 2): status strip
  "Gameplay options"; Navigate: the five groups in the panel's tab order
  (`GameplayOptionGroup`), each with the number saved on; Subject: the
  group's options in the .def's order, each with its On/Off state and the
  CLI marker; Detail: the focused option's label, its command-line flag,
  a two-line description and the panel's status line; Hints: L Previous,
  R Next, A On/Off, B Back (all clickable).
- Every option comes from `gameplay_options.def` through
  `gameplay_options[]` (read only; codex-gameplay-qol owns the file and
  was told, msg.py 2026-12-01). The .def has labels only, so the
  descriptions are a table in settings.c written from each option's
  paragraph in `docs/native/README.md` (line cited per entry).
- Input. Keyboard (display_sdl.c `key_bit`) and gamepad buttons
  (`gamepad_button_bit`, the DS bit of each button as `gamepad_keys`
  reads them) arrive as one `UI_KEYS` press each: Up/Down move through
  the group (wrapping), Left/Right and L/R change group, A toggles, B
  closes. Pointer: a click on a group selects it, a click on a row
  focuses and toggles it, hovering a row focuses it, a click on a hint
  does what its button does.
- Words: the screen's own are in the flagged table `port/ui/strings.[ch]`
  (S_GAMEPLAY_OPTIONS .. S_SETTINGS_FAILED); option labels are the .def's.

### Headless (captures and pointer tests)

`FFTA2_UI_SETTINGS=N` opens the screen at physical frame N of a
`--screens wide` run (`settings_frame`, ui.c:55-69). Script `pointer`
lines then reach it (`ui_input_event`), `--present-shot` shows it
(`ui_present_canvas` is uploaded by `stage_canvas`). Differences from the
window, by design of the test hook: the game keeps running under it and
saves are logged (`settings: save FLAG on|off`) instead of written.

## Device glyphs

`port/ui/glyphs.[ch]` picks the art (pure, tested); widgets.c draws it.
`ui_glyph` and `ui_hint_bar` follow the device last used: a key press
sets the keyboard, a gamepad button the gamepad and its layout
(`gamepad_used`, display_sdl.c:82-87, from what SDL says is printed on
the south button, `pad_layout` :72-80). Mouse input does not change it.
Headless runs start on the keyboard, or on `FFTA2_UI_DEVICE`
(keyboard, ds, nintendo, xbox, playstation; widgets.c:21-23).

| DS button | keyboard | DS / Nintendo pad | Xbox pad | PlayStation pad |
|---|---|---|---|---|
| A (east) | X keycap | com_key A | com_key B | circle |
| B (south) | Z keycap | com_key B | com_key A | cross |
| X (north) | S keycap | com_key X | com_key Y | triangle |
| Y (west) | A keycap | com_key Y | com_key X | square |
| L, R | Q, W keycaps | com_key L, R | com_key L, R | com_key L, R |
| D-pad | com_key D-pad | com_key D-pad | com_key D-pad | com_key D-pad |
| Start | Return keycap | Start / + | Menu | Options |
| Select | Delete keycap | Select / - | View | Create |

- The game's own art: com_key (`art_ui_texture("com_key")`, 32x224)
  has A, B, X, Y, L, R and the four D-pad directions, which the kit
  already used (cells in widgets.c `com_key_cells`). An Xbox pad's
  letters are the same four cells on other buttons. The D-pad art stays
  for arrow keys as views use it as scroll and tab arrows. No Start or
  Select art was found in com_key; other textures were not surveyed.
- Built at run time (nothing committed as images): keycaps and Start /
  Select pills (the hint bar's existing keycap, widened to its label; a
  16-wide cap is pixel-identical to before), and the PlayStation shapes
  on a round button in com_key A's lightest and darkest colours
  (`button_colours`, `shape_button`, widgets.c:189-261).
- `ui_glyph_ds` draws the DS art whatever the device (the settings
  screen's scroll arrows). `--screens ds`/`one` draw no kit glyphs.

## Verification

- `sh port/tests/settings_test.sh`: grouping, navigation, toggling, a
  failed save, B; with the ROM, pointer hits on the drawn screen, every
  label, description and screen word encodes in the game font and fits,
  previews `build/native/onescreen/settings-*.png` and `glyphs.png`.
  Red-checked by keeping the toggled state after a failed save.
- `sh port/tests/ui_views_test.sh` (glyph_test): the table above.
  Red-checked by swapping the Xbox A/B mapping.
- `sh port/tests/settings_pointer_test.sh`: the screen over the Shop
  (shop-details fixture, frame 4390): clicks save one option and leave the
  Shop's cursor alone; after Back the same click reaches the Shop.
- Goldens (2026-12-01, against the agent/onescreen worktree's set): view
  pixels changed only where views call `ui_glyph` directly for A/B/X/Y/L/R,
  now keyboard keycaps headless: battle 22110 (forecast Confirm/Back) and
  auction 6140-10550 (bid chips, Pass). Hint bars are unchanged.

## Gaps

- Reduced motion: the kit has no motion yet (no transitions in
  `port/ui`), so there is nothing to reduce and no setting.
- Option actions in Hints: no view shows them. The mask applied at boot
  is not kept where views can read it (`gameplay_apply_options`,
  main.c:722); in windowed runs `display_set_gameplay_settings` has its
  inputs, headless runs do not. Showing them needs that accessor and an
  edit in each owner's view (battle, party, pub, story); their labels are
  not in `strings.[ch]` yet.
- Opening by gamepad or mouse: only the keyboard hotkey opens it.
- Descriptions live in settings.c, not the .def (codex-gameplay-qol's).
