#include "kit_window.h"

#include <limits.h>

#include "art.h"
#include "kit.h"
#include "kit_anim.h"

/* V clamped to int: a coordinate that far out is off the canvas either way. */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

typedef struct {
    const char *texture;
    unsigned char rect[9];
    unsigned char flip[9];
} Style;

/* Piece i draws rect[i]; pieces run 3 x 3, top row first. */
static const Style styles[KIT_FRAME_COUNT] = {
    [KIT_FRAME_FRAMED] = {"win_sys_1", {0, 1, 2, 3, 4, 5, 6, 7, 8}, {0}},
    [KIT_FRAME_FULL] = {"win_sys_3", {0, 1, 2, 3, 4, 5, 6, 7, 8}, {0}},
    [KIT_FRAME_LIST] = {"win_sys_2", {0, 1, 2, 3, 4, 5, 6, 7, 8}, {0}},
    [KIT_FRAME_LIST_PLAIN] = {"win_sys_1", {0, 1, 2, 3, 4, 5, 6, 7, 8}, {0}},
    /* Obj_GetListFrameTextureRects.c:9-45; Obj_CreateListWindow.c:262-269 */
    [KIT_FRAME_LIST_MIRROR] = {"win_sys_2", {0, 1, 0, 3, 4, 3, 0, 1, 0},
                               {0, 0, KIT_FLIP_X, 0, 0, KIT_FLIP_X, KIT_FLIP_Y, KIT_FLIP_Y, KIT_FLIP_X | KIT_FLIP_Y}},
};

static KitPaint paint_of(const KitFrame *f)
{
    KitPaint p = kit_paint();
    if (f && f->color)
        p.tint = f->color | 0xff000000u;
    if (f && f->alpha > 0 && f->alpha < 31)
        p.alpha = f->alpha * 255 / 31;
    return p;
}

/* The texture in the frame's palette bank; a bank past the texture's
 * palette gives bank 0 (art.h). */
static int skin(const char *name, const KitFrame *f, UiImage *img)
{
    int bank = f && f->palette >= 0 ? f->palette : 1;
    if (art_ui_texture_palette(name, bank, img) == 0)
        return 0;
    return art_ui_texture_palette(name, 0, img);
}

void kit_frame_border(KitFrameStyle style, int *w, int *h)
{
    UiRect corner = {0, 0, 0, 0};
    if (style >= 0 && style < KIT_FRAME_COUNT)
        art_ui_texture_rect(styles[style].texture, styles[style].rect[0], &corner);
    if (w)
        *w = corner.w;
    if (h)
        *h = corner.h;
}

void kit_frame(Canvas *c, UiRect clip, UiRect r, KitFrameStyle style, const KitFrame *frame)
{
    if (!c || style < 0 || style >= KIT_FRAME_COUNT || r.w <= 0 || r.h <= 0)
        return;
    const Style *s = &styles[style];
    UiImage img;
    UiRect rect[9];
    if (skin(s->texture, frame, &img) != 0)
        return;
    for (int i = 0; i < 9; i++)
        if (art_ui_texture_rect(s->texture, s->rect[i], &rect[i]) != 0)
            return;
    /* draw sizes: corners their own, the rest stretched; a window lower
     * than its corners shortens them (Obj_CreateFramedWindow.c:168-267) */
    int cw[3] = {rect[0].w, r.w - rect[0].w - rect[2].w, rect[2].w};
    int rh[3] = {rect[0].h, r.h - rect[0].h - rect[6].h, rect[6].h};
    if (cw[1] < 0)
        cw[1] = 0;
    if (rh[1] < 0) {
        rh[0] += rh[1];
        rh[1] = 0;
        if (rh[0] < 0)
            rh[0] = 0;
    }
    int scale = frame && frame->scale > 0 ? frame->scale : 0x1000;
    /* scaled about the centre, the pieces laid one after another at their
     * scaled sizes (Obj_DrawWindowFrame.c:65-70, :113-126); in long long,
     * as far-off or huge windows overflow int */
    long long ox = ((long long)r.x * 4096 + (long long)(r.w >> 1) * (0x1000 - scale)) >> 12;
    long long oy = ((long long)r.y * 4096 + (long long)(r.h >> 1) * (0x1000 - scale)) >> 12;
    KitPaint paint = paint_of(frame);
    long long y = oy;
    for (int j = 0; j < 3; j++) {
        long long h = ((long long)rh[j] * scale) >> 12, x = ox;
        for (int i = 0; i < 3; i++) {
            long long w = ((long long)cw[i] * scale) >> 12;
            int k = 3 * j + i;
            UiRect src = rect[k];
            if (j == 0 && rh[0] < rect[k].h)
                src.h = rh[0];
            KitPaint p = paint;
            p.flip = s->flip[k];
            if (w > 0 && h > 0)
                kit_blit(c, clip, (UiRect){sat(x), sat(y), sat(w), sat(h)}, &img, src, p);
            x += w;
        }
        y += h;
    }
    if (frame && frame->title > 1)
        kit_window_title(c, clip, r, frame->title, style, -1);
    if (frame && frame->title2 > 1) {
        UiRect second = r;
        second.x = sat((long long)second.x + 72);
        kit_window_title(c, clip, second, frame->title2, style, -1);
    }
}

UiRect kit_frame_content(UiRect r, KitFrameStyle style)
{
    if (style < 0 || style >= KIT_FRAME_COUNT)
        return r;
    UiRect left = {0}, top = {0}, right = {0}, bottom = {0};
    const Style *s = &styles[style];
    art_ui_texture_rect(s->texture, s->rect[3], &left);
    art_ui_texture_rect(s->texture, s->rect[1], &top);
    art_ui_texture_rect(s->texture, s->rect[5], &right);
    art_ui_texture_rect(s->texture, s->rect[7], &bottom);
    long long w = (long long)r.w - left.w - right.w, h = (long long)r.h - top.h - bottom.h;
    UiRect in = {sat((long long)r.x + left.w), sat((long long)r.y + top.h), sat(w), sat(h)};
    if (in.w < 0)
        in.w = 0;
    if (in.h < 0)
        in.h = 0;
    return in;
}

KitFrame kit_frame_preset(int preset)
{
    KitFrame f = kit_frame_default();
    f.color = ui_rgb555(preset ? 0x161f : 0x1441);
    f.alpha = 19;
    return f;
}

void kit_message_frame(Canvas *c, UiRect clip, int x, int y, int w, int right, const KitFrame *frame)
{
    UiImage img;
    UiRect cap, body;
    KitFrame f = frame ? *frame : kit_frame_default();
    if (f.palette < 0)
        f.palette = 0; /* UiTexture_GetPaletteAddress(texture, 0), Obj_CreateSideSlidingMessageWindow.c */
    if (!c || skin("win_event", &f, &img) != 0 || art_ui_texture_rect("win_event", 0, &cap) != 0 ||
        art_ui_texture_rect("win_event", 1, &body) != 0)
        return;
    if (w < cap.w)
        w = cap.w;
    KitPaint p = paint_of(&f);
    int body_w = w - cap.w;
    if (right) {
        kit_blit(c, clip, (UiRect){x, y, cap.w, cap.h}, &img, cap, p);
        kit_blit(c, clip, (UiRect){sat((long long)x + cap.w), y, body_w, body.h}, &img, body, p);
    } else {
        kit_blit(c, clip, (UiRect){x, y, body_w, body.h}, &img, body, p);
        p.flip = KIT_FLIP_X;
        kit_blit(c, clip, (UiRect){sat((long long)x + body_w), y, cap.w, cap.h}, &img, cap, p);
    }
}

void kit_list_header_strip(Canvas *c, UiRect clip, UiRect r, const KitFrame *frame)
{
    UiImage img;
    UiRect piece[3], corner, corner_r;
    if (!c || skin("win_sys_2_1", frame, &img) != 0 || art_ui_texture_rect("win_sys_2", 0, &corner) != 0 ||
        art_ui_texture_rect("win_sys_2", 2, &corner_r) != 0)
        return;
    for (int i = 0; i < 3; i++)
        if (art_ui_texture_rect("win_sys_2_1", i, &piece[i]) != 0)
            return;
    /* each piece as wide as the frame piece above it, under the top row */
    long long w[3] = {corner.w, (long long)r.w - corner.w - corner_r.w, corner_r.w}, x = r.x;
    KitPaint p = paint_of(frame);
    for (int i = 0; i < 3; i++) {
        if (w[i] > 0)
            kit_blit(c, clip, (UiRect){sat(x), sat((long long)r.y + corner.h), sat(w[i]), piece[i].h}, &img, piece[i],
                     p);
        x += w[i] > 0 ? w[i] : 0;
    }
}

void kit_list_header_signal(Canvas *c, UiRect clip, UiRect r, const KitFrame *frame)
{
    UiImage img;
    UiRect head, body;
    KitFrame f = frame ? *frame : kit_frame_default();
    if (f.palette < 0)
        f.palette = 0;
    if (!c || skin("com_signal", &f, &img) != 0 || art_ui_texture_rect("com_signal", 6, &head) != 0 ||
        art_ui_texture_rect("com_signal", 7, &body) != 0)
        return;
    KitPaint p = paint_of(&f);
    int y = sat((long long)r.y + 1);
    kit_blit(c, clip, (UiRect){r.x, y, head.w, head.h}, &img, head, p);
    kit_blit(c, clip, (UiRect){sat((long long)r.x + head.w), y, sat((long long)r.w - head.w), body.h}, &img, body, p);
}

int kit_window_title_count(void)
{
    UiRect last, probe;
    int n = 0;
    if (art_ui_texture_rect("win_title", 1 << 20, &last) != 0)
        return 0;
    /* an index past the last gives the last (UiTexture_GetRect.c:9-17) */
    while (n < 64 && art_ui_texture_rect("win_title", n, &probe) == 0) {
        n++;
        if (probe.x == last.x && probe.y == last.y && probe.w == last.w && probe.h == last.h) {
            UiRect next;
            if (art_ui_texture_rect("win_title", n, &next) == 0 && next.x == last.x && next.y == last.y)
                break;
        }
    }
    return n;
}

int kit_window_title(Canvas *c, UiRect clip, UiRect r, int selector, KitFrameStyle style, int palette)
{
    UiImage img;
    UiRect rect;
    if (selector < 2 || art_ui_texture_rect("win_title", selector - 2, &rect) != 0)
        return 0;
    KitFrame f = kit_frame_default();
    f.palette = palette;
    if (c && skin("win_title", &f, &img) == 0)
        kit_blit(c, clip,
                 (UiRect){sat((long long)r.x + (style == KIT_FRAME_LIST ? 4 : 6)), sat((long long)r.y + 2), rect.w,
                          rect.h},
                 &img, rect, kit_paint());
    return rect.w;
}

void kit_choice_indicator(Canvas *c, UiRect clip, int text_x, int text_y, int selected, int disabled, int palette)
{
    UiImage img;
    UiRect rect;
    KitFrame f = kit_frame_default();
    f.palette = palette;
    if (!c || skin("win_misk", &f, &img) != 0 || art_ui_texture_rect("win_misk", selected ? 1 : 0, &rect) != 0)
        return;
    KitPaint p = kit_paint();
    if (disabled)
        p.tint = ui_rgb555(0x4210);
    kit_blit(c, clip, (UiRect){sat((long long)text_x - 12), sat((long long)text_y + 4), rect.w, rect.h}, &img, rect, p);
}

void kit_more_marker_at(Canvas *c, UiRect clip, int x, int y, unsigned int tick)
{
    UiImage img;
    UiRect rect;
    if (!c || art_ui_texture_palette("win_event", 1, &img) != 0 || art_ui_texture_rect("win_event", 2, &rect) != 0)
        return;
    kit_blit(c, clip,
             (UiRect){sat((long long)x - rect.w / 2), sat((long long)y + kit_more_marker(tick)), rect.w, rect.h}, &img,
             rect, kit_paint());
}

void kit_more_marker_draw(Canvas *c, UiRect clip, int x, int y, int w, int face, int right, unsigned int tick)
{
    /* x = inset + win.x + (w - face - 0x14) / 2 - markerW / 2; y = win.y + 0x32 */
    int face_w = face ? 0x40 : 0, inset = right ? 0x14 : face_w;
    kit_more_marker_at(c, clip, sat(inset + (long long)x + ((long long)w - face_w - 0x14) / 2), sat((long long)y + 0x32),
                       tick);
}

void kit_scrollbar_colors(Canvas *c, UiRect clip, int x, int y, int height, int visible, int total, int position,
                          unsigned int track, unsigned int thumb)
{
    if (!c || height <= 0)
        return;
    /* positions and products in long long: any of them may be near INT_MAX */
    int track_h = height - 0x12, top = sat((long long)y + 9);
    if (track_h < 0)
        track_h = 0;
    UiImage img;
    UiRect arrow;
    if (art_ui_texture_palette("com_figure", 0, &img) == 0 && art_ui_texture_rect("com_figure", 0x26, &arrow) == 0) {
        int ax = sat((long long)x + 4 - (arrow.w >> 1));
        KitPaint p = kit_paint();
        kit_blit(c, clip, (UiRect){ax, sat((long long)top - 2 - arrow.h), arrow.w, arrow.h}, &img, arrow, p);
        p.flip = KIT_FLIP_Y;
        kit_blit(c, clip, (UiRect){ax, sat((long long)top + track_h + 2), arrow.w, arrow.h}, &img, arrow, p);
    }
    kit_fill(c, clip, (UiRect){x, top, 8, track_h}, track);
    if (total <= 0 || visible <= 0)
        return;
    long long thumb_h = (long long)visible * track_h / total;
    if (thumb_h > track_h)
        thumb_h = track_h;
    long long offset = position >= (long long)total - visible ? track_h - thumb_h : (long long)position * track_h / total;
    if (offset < 0)
        offset = 0;
    kit_fill(c, clip, (UiRect){x, sat(top + offset), 8, (int)thumb_h}, thumb);
}

void kit_scrollbar(Canvas *c, UiRect clip, int x, int y, int height, int visible, int total, int position,
                   int track, int thumb)
{
    kit_scrollbar_colors(c, clip, x, y, height, visible, total, position, kit_color(track), kit_color(thumb));
}

void kit_scrollbar_hits(int x, int y, int height, UiRect *up, UiRect *track, UiRect *down)
{
    int left = sat((long long)x - 2);
    if (up)
        *up = (UiRect){left, y, 12, 10};
    if (track)
        *track = (UiRect){left, sat((long long)y + 10), 12, height > 16 ? height - 16 : 0};
    if (down)
        *down = (UiRect){left, sat((long long)y + height - 6), 12, 10};
}

void kit_screen_dim(Canvas *c, UiRect clip, UiRect r, int alpha)
{
    if (alpha < 1)
        alpha = 16;
    if (alpha > 31)
        alpha = 31;
    kit_fill(c, clip, r, UI_RGBA(0, 0, 0, alpha * 255 / 31));
}

void kit_screen_overlay(Canvas *c, UiRect clip, UiRect r, int mode)
{
    switch (mode) {
    case 0: break;
    case 1: kit_fill(c, clip, r, UI_RGBA(255, 255, 255, 255)); break;
    case 2: kit_fill(c, clip, r, UI_RGBA(0, 0, 0, 255)); break;
    case 3: kit_fill(c, clip, r, UI_RGBA(0, 0, 0, 16 * 255 / 31)); break;
    default: kit_fill(c, clip, r, kit_rgba(255, 0, 0, 10 * 255 / 31)); break;
    }
}

UiRect kit_window(Canvas *c, UiRect clip, UiRect r, KitFrameStyle style, const KitFrame *frame, int modal)
{
    if (modal)
        kit_screen_dim(c, clip, KIT_ALL, 16);
    kit_frame(c, clip, r, style, frame);
    return kit_frame_content(r, style);
}
