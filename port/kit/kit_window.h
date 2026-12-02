/* The game's windows as primitives: the frames Obj_DrawWindowFrame draws
 * (framed, full-width, list, message), window titles, the choice
 * indicator, the "more" marker, the scrollbar and the screen dim, each at
 * any position and size on the canvas, with the game's palettes, vertex
 * colour, alpha and open/close scale. Sources are src/main. */
#ifndef PORT_KIT_WINDOW_H
#define PORT_KIT_WINDOW_H

#include "kit_draw.h"

typedef enum {
    KIT_FRAME_FRAMED,       /* win_sys_1: framed and message boxes, frameStyle 0 (Obj_CreateFramedWindow.c:142-152) */
    KIT_FRAME_FULL,         /* win_sys_3: the full-width band, frameStyle 2 (:153-166) */
    KIT_FRAME_LIST,         /* win_sys_2 rects 0-8: list windows, style 0 (Obj_GetListFrameTextureRects.c:9-45) */
    KIT_FRAME_LIST_PLAIN,   /* win_sys_1: list style 1 */
    KIT_FRAME_LIST_MIRROR,  /* win_sys_2 rects {0,1,0,3,4,3,0,1,0}, the right and bottom pieces flipped: style 2 */
    KIT_FRAME_COUNT,
} KitFrameStyle;

typedef struct {
    int palette;            /* palette bank; -1 = Obj_GetWindowPaletteIndex's usual 1 (0 in field scenes) */
    unsigned int color;     /* vertex colour as a straight tint; 0 = white (window +0x1ac, init 0x7fff) */
    int alpha;              /* 0..31 as the game's frameAlpha; 0 = 31 */
    int scale;              /* fx12 about the centre; 0 = 0x1000 (kit_window_scale opens and closes) */
    int title;              /* window title selector (> 1 draws win_title rect selector - 2); 0 none */
    int title2;
} KitFrame;

static inline KitFrame kit_frame_default(void)
{
    return (KitFrame){-1, 0, 0, 0, 0, 0};
}

/* The frame of STYLE over R: corners at their own size, edges and centre
 * stretched, as the game's nine quads (Obj_DrawWindowFrame.c:94-144). */
void kit_frame(Canvas *c, UiRect clip, UiRect r, KitFrameStyle style, const KitFrame *frame);
/* The rectangle inside the frame's border (where content goes). */
UiRect kit_frame_content(UiRect r, KitFrameStyle style);
/* The style's corner size (its smallest sensible window is twice this). */
void kit_frame_border(KitFrameStyle style, int *w, int *h);

/* The game's two colour presets for the full-width band
 * (Obj_SetWindowFrameColorPreset, ObjWindowFrameColorPresets.c:15-18). */
KitFrame kit_frame_preset(int preset);

/* The event message window (kind 0; Obj_CreateSideSlidingMessageWindow.c):
 * win_event's body stretched and its 28x64 cap, 64 high, W wide. RIGHT is
 * placements 1 and 3 (the cap on the left); otherwise the cap is on the
 * right, mirrored. */
void kit_message_frame(Canvas *c, UiRect clip, int x, int y, int w, int right, const KitFrame *frame);
enum { KIT_MESSAGE_H = 0x40, KIT_MESSAGE_MIN_W = 0x88 };

/* A list window's overlays (Obj_CreateListWindow.c:155-199): layout 1's
 * win_sys_2_1 strip under the top row of the frame, layout 2's com_signal
 * header (rects 6 and 7) one pixel down. R is the window. */
void kit_list_header_strip(Canvas *c, UiRect clip, UiRect r, const KitFrame *frame);
void kit_list_header_signal(Canvas *c, UiRect clip, UiRect r, const KitFrame *frame);

/* Window title image SELECTOR (2..13: win_title rect SELECTOR - 2,
 * UiTexture_GetWindowTitleRect.c:8-11) at its place on window R: offset
 * (6, 2), or (4, 2) on a KIT_FRAME_LIST window. Returns its width. */
int kit_window_title(Canvas *c, UiRect clip, UiRect r, int selector, KitFrameStyle style, int palette);
int kit_window_title_count(void);

/* The choice indicator beside a row of text whose pen starts at TEXT_X,
 * TEXT_Y: win_misk rect 1 selected, rect 0 not, 8x8 at (-12, +4)
 * (Obj_DrawChoiceIndicators.c:13-86). DISABLED draws it in the game's
 * grey (vertex colour 0x4210). */
void kit_choice_indicator(Canvas *c, UiRect clip, int text_x, int text_y, int selected, int disabled, int palette);

/* The "more" marker of a message window at X, Y, W wide (win_event rect
 * 2, palette bank 1), bobbing with TICK (ObjMessageMarker.c:285-350).
 * FACE: the window shows a face; RIGHT: placements 1 and 3. */
void kit_more_marker_draw(Canvas *c, UiRect clip, int x, int y, int w, int face, int right, unsigned int tick);
/* The marker alone, centred on X with its top at Y. */
void kit_more_marker_at(Canvas *c, UiRect clip, int x, int y, unsigned int tick);

/* The scrollbar (UiScrollbar_Draw.c:53-163) with its top-left at X, Y and
 * HEIGHT tall overall: com_figure's arrow above and (flipped) below an
 * 8-pixel track, the thumb VISIBLE / TOTAL of it at POSITION. TRACK and
 * THUMB are kit_color indices (lists use their own bytes; Obj lists 0x2c
 * and 0x2d, or 0x2e and 0x2f for window palette 1). */
void kit_scrollbar(Canvas *c, UiRect clip, int x, int y, int height, int visible, int total, int position,
                   int track, int thumb);
/* The same with any colours. */
void kit_scrollbar_colors(Canvas *c, UiRect clip, int x, int y, int height, int visible, int total, int position,
                          unsigned int track, unsigned int thumb);
/* Its hit areas (UiList_AddScrollbarHitRects.c:10-37): up arrow, track,
 * down arrow. */
void kit_scrollbar_hits(int x, int y, int height, UiRect *up, UiRect *track, UiRect *down);

/* The screen overlay a modal window puts behind itself: black at ALPHA of
 * 31 (the game's default 16; Obj_DrawWindowFrame.c:50-62). */
void kit_screen_dim(Canvas *c, UiRect clip, UiRect r, int alpha);
/* Graphics_DrawFullscreenOverlay's modes: 1 white, 2 black, 3 black at
 * 16, any other red at 10 (GraphicsFadeSubScrollRuntime.c:927-1019). */
void kit_screen_overlay(Canvas *c, UiRect clip, UiRect r, int mode);

/* A whole window in one call: dim (when MODAL), frame, titles. Returns the
 * content rect. */
UiRect kit_window(Canvas *c, UiRect clip, UiRect r, KitFrameStyle style, const KitFrame *frame, int modal);

#endif
