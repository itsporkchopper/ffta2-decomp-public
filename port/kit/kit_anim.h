/* The game's UI motion as pure functions of a tick count: every curve the
 * menus use, with the game's constants. A tick is one update of the game's
 * UI task (the port runs one per frame). Nothing here keeps state: a
 * composer passes the tick it wants, so a capture at a given tick is the
 * same on every run. Sources are src/main unless an overlay is named. */
#ifndef PORT_KIT_ANIM_H
#define PORT_KIT_ANIM_H

/* FX sine and cosine of a 16-bit angle (0x10000 = a turn), fx12 (4096 =
 * 1.0): gFxSinCosTable[(angle >> 4) * 2] and [.. + 1] read from the ROM,
 * or the SDK's formula before a ROM is open. */
int kit_sin(unsigned int angle);
int kit_cos(unsigned int angle);

/* DSL image wave (draw-flag bits 4-5; UiElements_UpdateImageOffsets,
 * UiElementRuntime.c:487-536): the x offset at TICK for MODE 1-3. 24-tick
 * cycle: out over 6, back over 10, rest 8; 4 pixels; mode 1 moves left,
 * modes 2 and 3 right. 0 for mode 0. */
int kit_wave(int mode, unsigned int tick);

/* Opacity pulse 0..31 (UiObj_UpdatePulsingImageOpacity.c:9-37): a 37-tick
 * cycle, a half sine over 24 ticks then dark. */
int kit_pulse_opacity(unsigned int tick);

/* A UiObj show/hide transition (include/ui_transition_preset.h;
 * UiObj_PollVisibilityTransition.c:29-53,
 * UiObj_GetTransitionRenderParameters.c:28-37). */
typedef struct {
    int frames, dx, dy, fade;
} KitTransition;
/* At ELAPSED ticks into showing (HIDING 0) or hiding (1): the offset from
 * rest and the opacity 0..128. Showing eases out from the full offset to
 * rest; hiding eases in from rest to the full offset. Returns 1 while the
 * transition runs, 0 once it is over (rest when showing, gone when
 * hiding). */
int kit_transition(KitTransition t, int elapsed, int hiding, int *dx, int *dy, int *opacity);

/* The game's presets, by where it uses them. */
extern const KitTransition KIT_TRANSITION_TEXT_PANEL;    /* {6, 128, 0, 0} help/text panels */
extern const KitTransition KIT_TRANSITION_NUMBER;        /* {8, -40, 0, 1} number pair (gil) */
extern const KitTransition KIT_TRANSITION_FACE;          /* {6, -128, 0, 0} unit face window */
extern const KitTransition KIT_TRANSITION_FORECAST;      /* {6, 0, 88, 0} percent/value */
extern const KitTransition KIT_TRANSITION_FADE;          /* {8, 0, 0, 1} ov007 lists and icons */
extern const KitTransition KIT_TRANSITION_GROWTH;        /* {4, 0, 0, 1} unit growth */
extern const KitTransition KIT_TRANSITION_LIST_UP;       /* {8, 0, 144, 0} ov007 content lists */
extern const KitTransition KIT_TRANSITION_PAGE_ROW;      /* {8, -96, 0, 0} ov007 page row */
extern const KitTransition KIT_TRANSITION_PARTY_SIDE;    /* {4, 128, 0, 0} ov011 party panels */

/* UiSequence op 1 (UiSequence_StepPositionAndOpacity.c:26-69): K of D
 * steps of a move by DX, DY. FLAGS: 1 ease-out arrival, 2 ease-in
 * departure, 4 opacity rising, 8 opacity falling (0..128). */
void kit_sequence_tween(int flags, int k, int d, int dx, int dy, int *x, int *y, int *opacity);

/* Framed and list window scale (Obj_UpdateFramedWindow.c:26-34, :55-63):
 * fx12, +0x300 a tick to 0x1000 opening; closing -0x300 a tick, 0 once it
 * is 0xd6 or less. */
int kit_window_scale(int elapsed, int closing);
/* The two slides below are the game's, on its 256-pixel screen; on a
 * wider area use kit_screen.h's kit_slide_in, the same motion from any
 * edge.
 * Message window slide (Obj_UpdateMessageWindow.c:15-34): the window's x
 * ELAPSED ticks after opening, 0x18 pixels a tick from off screen to rest.
 * W is its width; RIGHT for placements 1 and 3 (it enters from x 0x100). */
int kit_message_slide(int elapsed, int w, int right);
/* List window slide (Obj_UpdateListWindow.c:47-139): x offset from rest
 * after a 5-tick delay, 16 pixels a tick; FROM_RIGHT is mode 1 (from
 * x 0x100), else mode 2 (from -1 - w). REST_X is where it stops. */
int kit_list_slide(int elapsed, int rest_x, int w, int from_right);

/* The "more" marker's drop below its rest, 0..3 pixels
 * (ObjMessageMarker.c:285-350): phase += 0x7d0 a tick. */
int kit_more_marker(unsigned int tick);
/* The battle map cursor's rise, 0..6 pixels (gMapCursorBobOffsets,
 * MapCursorCoreState.c:40-44; a 42-tick cycle). */
int kit_cursor_bob(unsigned int tick);
/* The menu grid cursor's and reward arrows' bob, -4..0 pixels: sin x 4
 * over periods {8, 16, 4} (ov007/MenuWidget_UpdateCellOverlayOscillation.c:8-35). */
int kit_grid_cursor_bob(unsigned int tick);
/* 1 for the first PERIOD ticks of every 2 x PERIOD (the facing arrows
 * blink with period 16). */
int kit_blink(unsigned int tick, int period);
/* The unit picture's frame at TICK: {0, 1, 0, 2}, 13 ticks each
 * (MenuGraphics_UpdateUnitAnimationAndPalettes.c:48-77). */
int kit_unit_frame(unsigned int tick);
/* The animated inline icons' rect step 0..2: 8 ticks each, the tick
 * wrapping at 240 (TextEncodingAndInlineGraphics.c:784-790). */
int kit_inline_step(unsigned int tick);

/* Screen brightness fade (GraphicsFadeSubScrollRuntime.c:293-296): the
 * level -16..16 at TICK of a fade from level FROM to TO asked over FRAMES
 * (it lands on update FRAMES + 1). For kit_brightness. */
int kit_fade_level(int from, int to, int frames, int tick);
/* Color_PulseTint's strength 5..31 at TICK for a colour of grey level
 * GRAY (0..31): a 30-tick period (battle target units). */
int kit_pulse_strength(unsigned int tick, int gray);
/* The counting number (UiWindow_AdjustAnimatedNumber,
 * UiWindowResourceLoadRuntime.c:245-349): the value shown TICK updates
 * into a change from FROM to TO, min(|delta|, 20) linear steps. */
long kit_count_step(long from, long to, int tick);
/* Key repeat (Pad.c:29-31, :64-86): 1 on the ticks a key held for HELD
 * ticks (0 = the press) acts: the press, then from 17 ticks every 4. */
int kit_key_repeat(int held);

/* Typewriter reveal (Obj_BuildWindowTextPage.c:213-221): glyphs shown
 * TICK updates after a page of text starts, 2 ticks a glyph with the
 * game's text delay on (DELAY 1), all at once without. */
int kit_reveal(int tick, int delay);

#endif
