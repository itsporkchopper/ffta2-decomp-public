/* Game-shaped content on a 16:9 canvas.
 *
 * Some of the game's art is authored for the 256 x 192 screen and relies
 * on its edges: a banner's bars run off both sides and its words slide in
 * from 256 pixels out, a sub-screen scene keeps filler rows below row 192,
 * a layout's panels sit at screen positions. Drawn raw at a point of the
 * 640 x 360 canvas (kit_display_draw, kit_nc_scene_draw, kit_layout_draw)
 * they are whole and unclipped, which is right for taking them apart and
 * wrong for showing them as the game does. A view gives the game's screen
 * back as a movable, resizable box: the content is drawn as on a W x H
 * screen, cut at that screen's edges, and the screen is placed in AREA by
 * FIT (kit_screen.h):
 *
 *   KIT_FIT_NONE     the game's own pixels, at ANCHOR of AREA
 *   KIT_FIT_INTEGER  the largest whole multiple inside AREA
 *   KIT_FIT_CONTAIN  the largest size inside AREA
 *   KIT_FIT_COVER    fills AREA edge to edge (a banner across the whole
 *                    16:9 canvas, its slides entering from the canvas
 *                    edges); what falls outside AREA is cut
 *   KIT_FIT_STRETCH  AREA itself
 *
 * Nothing is drawn outside AREA or CLIP. */
#ifndef PORT_KIT_VIEW_H
#define PORT_KIT_VIEW_H

#include "kit_display.h"
#include "kit_layout.h"
#include "kit_screen.h"

/* Draws the content with its screen's top-left at X, Y; CLIP is that
 * screen (already cut to what may be drawn). */
typedef void (*KitViewDraw)(Canvas *c, UiRect clip, int x, int y, void *user);

/* DRAW as on a W x H screen (1 .. UI_W by 1 .. UI_H), placed in AREA.
 * Returns the box the screen takes on the canvas (zero on bad arguments
 * or no memory, drawing nothing). */
UiRect kit_view(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, int w, int h, KitViewDraw draw,
                void *user);

/* A display instance as the game shows it: on the DS screen with its
 * origin where the game puts it (KitDisplayInfo.origin_x/y; the screen's
 * centre when the table has none). */
UiRect kit_view_display(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, const KitDisplay *d, int tick,
                        const KitDisplayDraw *opt);
/* Sub-screen scene I as the DS shows it: its top 256 x 192. */
UiRect kit_view_scene(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, int scene);
/* A layout on its DS screen. */
UiRect kit_view_layout(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, KitLayout *l,
                       const KitLayoutDraw *options);

#endif
