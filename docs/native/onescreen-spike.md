# One-screen UI: layer lifting spike (2026-12-01)

Question (spec section 6): can DS panels be lifted off their backgrounds
by layer, so a fallback looks designed rather than cropped?

Fixture: the redesign's shop `details.script` on `details.sav`, physical
frame 4380 (buy list on engine A, Item Info on engine B). Dumped with the
new `--compose-dump FRAME:PATH` (`port/runtime/main.c`), split per layer
with `lift_layers` (`port/ui/lift.c`).

Findings:

- Engine A (the shop list screen) draws the whole interactive panel in
  the 3D layer (BG0): list window, rows, text, gil plate, description box
  and hint buttons, over the 3D shop room, semi-transparent. BG1-BG3 are
  empty and OBJ carries only a few icons. Lifting by 2D layer separates
  nothing on this screen.
- Engine B (Item Info) puts the panel frames and the swirl background in
  the same layer (BG3), text in BG1, gauges in BG0, icons in OBJ. Lifting
  BG1+BG0+OBJ gives floating text with no frame; BG3 cannot be split.
- The CPU compose frame keeps 3D colour and alpha per pixel but no polygon
  id (`port/runtime/gpu2d.c` compose_line), so windows and room are one
  surface on the CPU.
- The draw-scope mechanism already exists: `battle_wide_set_scope`
  (`port/runtime/battle_wide.c`) tags polygons by the routed game draw
  function (world, backdrop, overlay, HUD), and `gpu3d.c` emits a second,
  widened list per scope.

- Draw scopes separate the 3D (same fixture, frame 4380, `--wide-shot`
  with the wide list enabled in the shop and HUD-scope polygons left out
  of it): the widened render shows the shop room and its wallpaper with no
  window, row or text. Unrouted drawing (the game's windows and menus)
  defaults to `BATTLE_HUD`; the room arrives through routed map drawing.
  The DS list is untouched, so DS pictures and RAM are unaffected.

Decisions:

1. 2D layer lifting is not a fallback strategy. The fallback draws the
   scene's 3D room full-bleed (wide list, HUD scope dropped) and engine A's
   HUD-scope geometry (its windows) as a panel over it; an engine-B screen
   is shown whole at 1:1. It is counted by `--layout-check`. Designed views
   draw their own panels from game state.
2. 3D backdrops behind designed views (shops, towns, auction hall, party
   lineup) come from the widened 3D list with HUD-scope polygons dropped.
   The wide list must run outside battle whenever a map is loaded.
3. `lift_layers` stays for sprites and art that sit alone in one layer
   (unit lineups, map markers) where a view wants the game's own pixels.
