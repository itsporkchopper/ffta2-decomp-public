/* Drawing and input helpers shared by the shell views (title, name entry,
 * save/load, credits; docs/native/views/shell.md). */
#ifndef PORT_UI_SHELL_KIT_H
#define PORT_UI_SHELL_KIT_H

#include "canvas.h"
#include "dsl.h"
#include "textwin.h"
#include "view.h"

/* Draw every image element in group GROUP_ID's span of LAYOUT_ID (its
 * descendants), each at OX + e->x, OY + e->y: OX, OY is where the DS
 * screen's top-left lands. Returns the images drawn. */
int shell_draw_group(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int group_id);
/* One image element by id, at OX + e->x, OY + e->y. */
int shell_draw_element(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int element_id);

/* A number group (kind 1, number mode 1) of LAYOUT_ID showing VALUE as
 * UiNumber_SetValue does (dsl.md "Kind 1"): its digit images right-aligned,
 * leading zeros hidden unless the group's flag bit 4 asks for padding, the
 * value clamped to its digits; digit d is texture rect base + d. */
void shell_draw_number(Canvas *c, UiRect clip, int ox, int oy, const Dsl *dsl, int layout_id, int group_id, long value);

/* Redraw a box the game builds from several image elements (IDS of
 * LAYOUT_ID: corners, edges, body) at TARGET, per axis: an element that
 * reaches within 16 pixels of both sides of the elements' bounding box
 * keeps both distances and stretches as the game's quads do; one near only
 * the far side keeps its distance to it; any other keeps its distance to
 * the near side; the last two keep their size. */
void shell_rebox(Canvas *c, UiRect clip, const Dsl *dsl, int layout_id, const int *ids, int count, UiRect target);

/* A scratch layer: draw into it, then composite it over C inside R at
 * ALPHA / 31, as a DS polygon alpha blends. */
Canvas *shell_layer(void);
void shell_layer_composite(Canvas *c, UiRect r, int alpha);

/* Darken (or lighten) R as ENGINE's master brightness and its colour
 * effect's brightness change do on DS line Y of the frame just drawn
 * (gpu2d_compose_frame). For natively drawn art that the DS fades with
 * the screen. */
void shell_brightness(Canvas *c, UiRect r, int engine, int y);
/* The same for art drawn over the widened 3D, which the presentation
 * fades itself: only the canvas's drawn pixels change. */
void shell_brightness_art(Canvas *c, UiRect r, int engine, int y);

/* Fill the canvas outside COLUMN by extending its left and right edges:
 * each side takes the average colour of the column's outer 16 pixels over
 * 32 rows around each line, darkening toward the canvas edge. */
void shell_extend_sides(Canvas *c, UiRect column);
/* Fill the canvas around PICTURE from its own edges: above and below it
 * each column takes the average of the picture's outer 2 rows over 96
 * columns around it, darkening toward the canvas edge; then the sides as
 * shell_extend_sides does, from the outer 2 columns. */
void shell_extend_around(Canvas *c, UiRect picture);

/* 1 when ENGINE's DS screen shows one colour (black while it is powered
 * off, as gpu2d_screens_rgb shows it); *RGBA gets the colour, opaque. */
int shell_screen_flat(int engine, unsigned int *rgba);

/* A moment between scenes, as the DS shows it (ENGINE is the screen that
 * carries the scene, the lower): the whole canvas in that screen's one
 * colour when it is flat (black between scenes), else that screen 1:1
 * and centred with the canvas around it filled from its own edges. */
void shell_transition(Canvas *c, ViewFrame *frame, int engine);

/* The game's open text windows (prompts, notices, choices) as modals over
 * AREA, and their pointer handling: */
typedef struct {
    TextWindows windows;
    UiRect drawn[TEXTWIN_MAX];
    int index[TEXTWIN_MAX], count;
    int waits_a, choosing;
} ShellWindows;
/* Read, steer and draw; returns the windows drawn. */
int shell_windows_draw(Canvas *c, ShellWindows *w, UiRect area);
int shell_windows_pointer(ShellWindows *w, const UiEvent *e);

/* Glyph bytes as a one-line text (encoded, ends at 0 or LENGTH). */
int shell_text_width(const unsigned char *encoded, int length);

#endif
