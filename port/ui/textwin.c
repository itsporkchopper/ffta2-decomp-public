/* Text windows: reader, native layout and input. Every offset is from
 * docs/native/views/windows.md (sections 0-2 and the read recipe in 5) and
 * include/obj_window.h. */
#include "textwin.h"

#include <string.h>

#include "art.h"
#include "font.h"
#include "input.h"
#include "motion.h"
#include "ram.h"
#include "widgets.h"

enum {
    OBJ_MANAGER = 0x021299e8,   /* gObjManager: +4 list (+0 head) */
    TEXT_OBJECTS = 0x021299d0,  /* gTextObjectLists: +0 head */
    EVENT_FACE = 0x0212eff8,    /* gEventMessageTaskState: +0x10 face texture entry */
    WINDOW_LIMIT = 64, OBJECT_LIMIT = 512,
    TEXT = 0x274,               /* ObjWindowTextState */
    KEY_A = 0x1, KEY_UP = 0x40, KEY_DOWN = 0x80,
    ROW_H = 16, PAD_X = 12, PAD_Y = 8,
};

/* ---- reader ---- */

/* The TextObject with id ID, or 0 (TextObject_FindById.c:3-17). */
static uint32_t find_object(int id)
{
    if (id < 0)
        return 0;
    uint32_t t = ui_read32(TEXT_OBJECTS);
    for (int guard = 0; guard < OBJECT_LIMIT && ui_in_main_ram(t, 0x158); guard++, t = ui_read32(t + 4))
        if ((int16_t)ui_read16(t + 8) == id)
            return t;
    return 0;
}

/* R from TextObject T (windows.md section 0). */
static void read_row(uint32_t t, TextRow *r)
{
    memset(r, 0, sizeof *r);
    r->choice = -1;
    r->object_id = (int16_t)ui_read16(t + 8);
    r->x = (int16_t)ui_read16(t + 0xa);
    r->y = (int16_t)ui_read16(t + 0xc);
    /* drawn only when visible and its start delay has run out */
    int shown = (ui_read32(t + 0x20) & 1) && ui_read32(t + 0x1c) == 0;
    uint32_t text = ui_read32(t + 0x11c);
    int revealing = shown;
    for (int i = 0; i < TEXTWIN_GLYPHS; i++) {
        unsigned int slot = ui_read16(t + 0x26 + 4 * i);
        if (!(slot & 0x8000))
            break;
        unsigned char b = ui_in_main_ram(text, i) ? ui_read8(text + i) : 0;
        unsigned char xoff = ui_read8(t + 0x24 + 4 * i);
        r->glyphs = i + 1;
        r->width = xoff + (b ? font_glyph_width(b) : 0);
        if (revealing && (slot & 0x3ff) == 0 && b) {
            r->text[i] = b;
            r->xoff[i] = xoff;
            r->palette[i] = (unsigned char)(slot >> 10 & 31);
            r->revealed = i + 1;
        } else {
            revealing = 0;
        }
    }
    r->text[r->revealed] = 0;
    if (shown)
        for (int i = 0; i < TEXTWIN_GRAPHICS; i++) {
            uint32_t g = t + 0x128 + 8 * i;
            if (!(ui_read8(g + 6) & 1))
                continue;
            TextGraphic *out = &r->graphics[r->graphic_count++];
            out->id = ui_read32(g);
            out->x = ui_read8(g + 4);
            out->y = ui_read8(g + 5);
        }
}

/* Add the TextObject with id ID unless a row already holds it. */
static TextRow *add_object(TextWindow *w, int id, int column)
{
    if (id < 0)
        return NULL;
    for (int i = 0; i < w->row_count; i++)
        if (w->rows[i].object_id == id)
            return &w->rows[i];
    uint32_t t = find_object(id);
    if (!t || w->row_count >= TEXTWIN_ROWS)
        return NULL;
    TextRow *r = &w->rows[w->row_count++];
    read_row(t, r);
    r->column = column;
    return r;
}

/* face%03d of the shared event face texture (windows.md section 3). */
static void read_face(TextWindow *w)
{
    uint32_t entry = ui_read32(EVENT_FACE + 0x10);
    if (!ui_in_main_ram(entry, 0x24))
        return;
    char name[8];
    for (int i = 0; i < 8; i++)
        name[i] = (char)ui_read8(entry + 0x1c + i);
    if (memcmp(name, "face", 4) != 0 || name[7] != 0)
        return;
    int id = 0;
    for (int i = 4; i < 7; i++) {
        if (name[i] < '0' || name[i] > '9')
            return;
        id = id * 10 + name[i] - '0';
    }
    w->face_id = id;
    w->face_flipped = (ui_read32(entry + 0xc) & 0x8000) != 0;
}

static void read_text_window(uint32_t a, TextWindow *w)
{
    uint32_t text = a + TEXT;
    w->page_state = (int)ui_read32(text + 0x14);
    w->advance_mode = (int)ui_read32(text + 0x10);
    w->more_pages = (int16_t)ui_read16(text + 0x04) > 0;
    uint32_t flags = ui_read32(text + 0xdc);
    int count = ui_read8(text + 0xa4);
    if (count > 4)
        count = 4;
    /* line ids: kind 0 three at +0x354; kind 1 ten at +0x354, ten at +0x368 */
    int lines = w->kind == TEXTWIN_MESSAGE ? 3 : 10;
    for (int i = 0; i < lines; i++)
        add_object(w, (int16_t)ui_read16(a + 0x354 + 2 * i), 0);
    if (w->kind == TEXTWIN_FRAMED)
        for (int i = 0; i < 10; i++)
            add_object(w, (int16_t)ui_read16(a + 0x368 + 2 * i), 1);
    /* choice rows (text +0xac ids, +0xb4 flags), deduplicated with the lines */
    for (int i = 0; i < count; i++) {
        TextRow *r = add_object(w, (int16_t)ui_read16(text + 0xac + 2 * i), 0);
        if (r) {
            r->choice = i;
            r->disabled = ui_read32(text + 0xb4 + 4 * i) & 1;
        }
    }
    w->choice_count = count;
    w->visible_rows = count;
    w->cursor = ui_read8(text + 0xa6);
    /* choices take keys only while the window is current (ObjMessageMarker.c:172) */
    w->cursor_shown = w->page_state == 7 && count > 0;
    w->choosing = w->cursor_shown && w->current;
    /* a shown page without choices: modes 1 and 2 wait for A unless input is
     * suppressed; a framed window without page advance waits for its owner
     * (ObjMessageMarker.c:56, :104-142) */
    int advance = w->kind == TEXTWIN_MESSAGE || (ui_read32(a + 0x38c) & 1);
    w->waits_a = w->page_state == 2 && count == 0 && (w->advance_mode == 1 || w->advance_mode == 2) &&
                 !(flags & 2) && advance;
    if (w->kind == TEXTWIN_MESSAGE) {
        w->more_marker = w->advance_mode == 1 && w->page_state == 2 && count == 0;
        w->placement = (int)ui_read32(a + 0x35c);
        w->face = ui_read32(a + 0x360) != 0;
        if (w->face)
            read_face(w);
    } else {
        w->frame_style = (int)ui_read32(a + 0x388);
    }
}

static void read_list_window(uint32_t a, TextWindow *w)
{
    int count = ui_read8(a + 0x68c), visible = ui_read8(a + 0x68d);
    int selected = ui_read8(a + 0x68e), within = ui_read8(a + 0x68f);
    int first = selected - within;
    if (first < 0)
        first = 0;
    w->page_state = -1;
    w->choice_count = count;
    w->cursor = selected;
    w->first_visible = first;
    w->visible_rows = visible;
    /* the cursor is drawn without regard to input (Obj_DrawListWindow.c:142, :182) */
    w->cursor_shown = ui_read16(a + 0x832) != 0 && w->status != 1;
    /* lifecycle 4 takes input while current (Obj_UpdateListWindow.c:88-138) */
    w->choosing = w->lifecycle == 4 && w->current;
    /* only the rows in view (Obj_ProcessListInput.c:283-290) */
    for (int i = first; i < first + visible && i < count && i < 0x80; i++)
        for (int column = 0; column < 2; column++) {
            uint32_t t = ui_read32(a + (column ? 0x474 : 0x274) + 4 * i);
            if (!ui_in_main_ram(t, 0x158) || w->row_count >= TEXTWIN_ROWS)
                continue;
            TextRow *r = &w->rows[w->row_count++];
            read_row(t, r);
            r->column = column;
            r->choice = i;
            r->disabled = ui_read8(a + 0x79c + i) & 1;
        }
}

int textwin_read(TextWindows *out)
{
    memset(out, 0, sizeof *out);
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (!ui_in_main_ram(list, 4))
        return 0;
    uint32_t a = ui_read32(list);
    for (int guard = 0; guard < WINDOW_LIMIT && out->count < TEXTWIN_MAX && ui_in_main_ram(a, 0x908);
         guard++, a = ui_read32(a + 4)) {
        uint32_t kind = ui_read32(a + 0xc);
        if (kind > 2 || ui_read32(a + 0x1a4) == 5)
            continue;
        TextWindow *w = &out->w[out->count++];
        uint32_t flags = ui_read32(a + 0x270);
        w->kind = (int)kind;
        w->id = (int)ui_read32(a + 8);
        w->rect = (UiRect){(int16_t)ui_read16(a + 0x10), (int16_t)ui_read16(a + 0x12), ui_read16(a + 0x14), ui_read8(a + 0x16)};
        w->lifecycle = (int)ui_read32(a + 0x1a0);
        w->status = (int)ui_read32(a + 0x1a4);
        w->draw_enabled = flags >> 2 & 1;
        w->current = flags >> 4 & 1;
        w->centered = kind == TEXTWIN_FRAMED && (flags >> 7 & 1);
        w->placement = -1;
        w->face_id = -1;
        w->frame_style = -1;
        if (kind == TEXTWIN_LIST)
            read_list_window(a, w);
        else
            read_text_window(a, w);
    }
    return out->count;
}

/* ---- layout ---- */

typedef struct {
    int lines;          /* rows of 16 */
    int min_x, min_y;   /* the rows' DS origin */
    int content_w;
} Metrics;

static int row_line(const TextWindow *w, const TextRow *r, const Metrics *m)
{
    if (w->kind == TEXTWIN_LIST)
        return r->choice - w->first_visible;
    return (r->y - m->min_y + ROW_H / 2) / ROW_H;
}

static Metrics metrics(const TextWindow *w)
{
    Metrics m = {0, 0x7fff, 0x7fff, 0};
    for (int i = 0; i < w->row_count; i++) {
        const TextRow *r = &w->rows[i];
        if (r->column == 0 && r->x < m.min_x)
            m.min_x = r->x;
        if (r->y < m.min_y)
            m.min_y = r->y;
    }
    if (m.min_x == 0x7fff)
        m.min_x = 0;
    int primary = 0, secondary = 0;
    for (int i = 0; i < w->row_count; i++) {
        const TextRow *r = &w->rows[i];
        int line = row_line(w, r, &m) + 1;
        if (line > m.lines)
            m.lines = line;
        if (r->column == 0 && r->x - m.min_x + r->width > primary)
            primary = r->x - m.min_x + r->width;
        if (r->column == 1 && r->width > secondary)
            secondary = r->width;
    }
    if (w->kind == TEXTWIN_LIST && w->visible_rows > m.lines)
        m.lines = w->visible_rows;
    if (w->kind == TEXTWIN_MESSAGE && m.lines < 3)
        m.lines = 3; /* the game's message window holds three rows (height 0x40) */
    if (m.lines < 1)
        m.lines = 1;
    m.content_w = primary + (secondary ? 16 + secondary : 0);
    return m;
}

/* The portrait beside a dialogue box, when one is shown and drawable. */
static int face_image(const TextWindow *w, UiImage *img)
{
    return w->kind == TEXTWIN_MESSAGE && w->face && w->face_id > 0 && art_face(w->face_id, img) == 0;
}

/* The game draws the face at the window's left for placements 0/2 and its
 * right for 1/3 (Obj_DrawMessageWindow.c:14-25). */
static int face_left(const TextWindow *w) { return w->placement != 1 && w->placement != 3; }

UiRect textwin_layout(const TextWindow *w, UiRect area, int style)
{
    if (style == TEXTWIN_INLINE)
        return area;
    Metrics m = metrics(w);
    int h = m.lines * ROW_H + 2 * PAD_Y;
    if (style == TEXTWIN_DIALOGUE) {
        UiImage face;
        int fw = face_image(w, &face) ? face.w + 4 : 0;
        int bw = 448;
        if (bw > area.w - 16 - fw)
            bw = area.w - 16 - fw;
        if (bw < 0)
            bw = 0;
        if (h > area.h - 8)
            h = area.h - 8;
        if (h < 0)
            h = 0;
        int x = area.x + (area.w - bw - fw) / 2 + (fw && face_left(w) ? fw : 0);
        return (UiRect){x, area.y + area.h - h - 8, bw, h};
    }
    int bw = m.content_w + 2 * PAD_X;
    if (bw < 96)
        bw = 96;
    if (bw > area.w)
        bw = area.w;
    if (h > area.h)
        h = area.h;
    return (UiRect){area.x + (area.w - bw) / 2, area.y + (area.h - h) / 2, bw, h};
}

/* Row ROW's band and its text's x inside BOX. */
static int row_place(const TextWindow *w, UiRect box, int row, UiRect *band, int *text_x)
{
    if (row < 0 || row >= w->row_count)
        return 0;
    const TextRow *r = &w->rows[row];
    Metrics m = metrics(w);
    int line = row_line(w, r, &m);
    if (line < 0 || line >= m.lines)
        return 0;
    *band = (UiRect){box.x + 4, box.y + PAD_Y + line * ROW_H, box.w - 8, ROW_H};
    if (r->column == 1)
        *text_x = box.x + box.w - PAD_X - r->width;
    else if (w->centered)
        *text_x = box.x + (box.w - r->width) / 2;
    else
        *text_x = box.x + PAD_X + r->x - m.min_x;
    return 1;
}

int textwin_row_band(const TextWindow *w, UiRect box, int row, UiRect *band)
{
    int x;
    return row_place(w, box, row, band, &x);
}

/* ---- drawing ---- */

/* motion.h keys: 0x5400 + the window id's low byte */
enum { MOTION_MODAL = 0x5400, MODAL_FADE_FRAMES = 6 };

static void draw_face(Canvas *c, const TextWindow *w, UiRect box, UiRect clip)
{
    UiImage face;
    if (!face_image(w, &face))
        return;
    int x = face_left(w) ? box.x - 4 - face.w : box.x + box.w + 4;
    int y = box.y + box.h - face.h;
    static unsigned int mirrored[192 * 192];
    if (w->face_flipped && face.w * face.h <= (int)(sizeof mirrored / sizeof *mirrored)) {
        for (int j = 0; j < face.h; j++)
            for (int i = 0; i < face.w; i++)
                mirrored[j * face.w + i] = face.px[j * face.w + face.w - 1 - i];
        face.px = mirrored;
    }
    canvas_blit(c, clip, x, y, &face, (UiRect){0, 0, face.w, face.h});
}

static void draw_marker(Canvas *c, UiRect box, UiRect clip)
{
    /* the page's "more" marker: a small downward triangle, bottom right */
    int x = box.x + box.w - PAD_X - 7, y = box.y + box.h - PAD_Y + 1;
    for (int i = 0; i < 4; i++) {
        UiRect line = ui_rect_intersect((UiRect){x + i, y + i, 7 - 2 * i, 1}, clip);
        if (line.w > 0 && line.h > 0)
            canvas_fill(c, line, UI_RGBA(255, 224, 160, 255));
    }
}


/* A row's inline graphics (TextObject +0x128: button icons, item icons) at
 * their x offsets, through the font's inline-graphic hook (inline_graphic.c). */
static void draw_graphics(Canvas *c, const TextRow *r, UiRect clip, int x, int y)
{
    FontInlineGraphic hook = font_inline_graphic();
    if (!hook)
        return;
    for (int i = 0; i < r->graphic_count; i++)
        hook(c, clip, x + r->graphics[i].x, y, r->graphics[i].id);
}
void textwin_draw(Canvas *c, const TextWindow *w, UiRect area, int style)
{
    UiRect box = textwin_layout(w, area, style);
    UiRect clip = ui_rect_intersect(area, (UiRect){0, 0, UI_W, UI_H});
    if (clip.w <= 0 || clip.h <= 0 || box.w <= 0 || box.h <= 0)
        return;
    /* a modal fades in with its scrim (spec "Motion"; motion.h: at once
     * with reduced motion); its choices take clicks from the first frame */
    int fade = style == TEXTWIN_MODAL ? motion_fade(MOTION_MODAL + (w->id & 0xff), 1, MODAL_FADE_FRAMES) : 255;
    static unsigned int saved[UI_W * UI_H];
    UiRect faded = ui_rect_intersect(box, clip);
    if (style == TEXTWIN_MODAL)
        canvas_dim(c, clip, 128 * fade / 255);
    if (fade < 255)
        canvas_save(c, faded, saved);
    int tint = style == TEXTWIN_MODAL ? UI_PANEL_MODAL : style == TEXTWIN_DIALOGUE ? UI_PANEL_DARK : UI_PANEL_INFO;
    UiRect panel = ui_rect_intersect(box, clip);
    if (panel.w > 0 && panel.h > 0)
        ui_panel(c, panel, tint);
    if (style == TEXTWIN_DIALOGUE)
        draw_face(c, w, box, clip);
    UiRect inner = ui_rect_intersect((UiRect){box.x + 4, box.y + 4, box.w - 8, box.h - 8}, clip);
    for (int i = 0; i < w->row_count && inner.w > 0 && inner.h > 0; i++) {
        const TextRow *r = &w->rows[i];
        UiRect band;
        int x;
        if (!row_place(w, box, i, &band, &x))
            continue;
        UiRect text_clip = ui_rect_intersect(band, inner);
        if (text_clip.w <= 0 || text_clip.h <= 0)
            continue;
        int selected = w->cursor_shown && r->choice >= 0 && r->choice == w->cursor;
        if (selected && r->column == 0)
            ui_bar(c, text_clip, UI_RGBA(236, 120, 64, 200));
        int ink = r->disabled ? UI_INK_DIM : UI_INK;
        for (int g = 0; g < r->revealed; g++) {
            unsigned char b = r->text[g];
            if ((b & 0xc0) == 0xc0)
                continue; /* font_draw would take it for a control code */
            font_draw(c, text_clip, x + r->xoff[g], band.y, &b, 1, ink);
        }
        draw_graphics(c, r, text_clip, x, band.y);
    }
    if (w->more_marker && inner.w > 0 && inner.h > 0)
        draw_marker(c, box, inner);
    if (fade < 255)
        canvas_mix_saved(c, faded, saved, fade);
}

void textwin_draw_at(Canvas *c, const TextWindow *w, int ox, int oy, UiRect clip)
{
    clip = ui_rect_intersect(clip, (UiRect){0, 0, UI_W, UI_H});
    for (int i = 0; i < w->row_count; i++) {
        const TextRow *r = &w->rows[i];
        int ink = r->disabled ? UI_INK_DIM : UI_INK;
        for (int g = 0; g < r->revealed; g++) {
            unsigned char b = r->text[g];
            if ((b & 0xc0) == 0xc0)
                continue; /* font_draw would take it for a control code */
            font_draw(c, clip, ox + r->x + r->xoff[g], oy + r->y, &b, 1, ink);
        }
        draw_graphics(c, r, clip, ox + r->x, oy + r->y);
    }
}

/* ---- input ---- */

/* A clicked row: steered to one press at a time, then confirmed. */
static struct {
    int active, window, kind, row, presses;
    int grace;   /* frames to wait for a list that is still opening */
} target;

/* A list window's rows are up before it takes input (lifecycle 4,
 * Obj_UpdateListWindow.c:88-138): a click on a row while it opens waits
 * up to this many frames for it (the pub menu, quest movie counts
 * 47100-47130) instead of being dropped. */
enum { OPENING_GRACE = 90 };

void textwin_steer_cancel(void) { target.active = 0; }

static void press(unsigned int keys) { ui_inject_buttons(keys, 1); }

/* One step toward the target in W: a move, or A on arrival. Gives up when
 * the cursor no longer takes input or has not arrived after more presses
 * than there are rows. */
static void step(const TextWindow *w)
{
    if (!w->choosing && target.grace > 0) {
        target.grace--;
        return;
    }
    if (!w->choosing || target.row >= w->choice_count || target.presses > w->choice_count + 4) {
        target.active = 0;
        return;
    }
    if (w->cursor != target.row) {
        press(w->cursor < target.row ? KEY_DOWN : KEY_UP);
        target.presses++;
        return;
    }
    press(KEY_A);
    target.active = 0;
}

void textwin_steer(const TextWindows *windows)
{
    if (!target.active || ui_input_pending())
        return;
    for (int i = 0; i < windows->count; i++)
        if (windows->w[i].id == target.window && windows->w[i].kind == target.kind) {
            step(&windows->w[i]);
            return;
        }
    target.active = 0;
}

int textwin_pointer(const TextWindow *w, UiRect drawn, float x, float y)
{
    if (!ui_hit(drawn, x, y))
        return 0;
    if (w->choosing || (w->kind == TEXTWIN_LIST && w->lifecycle <= 4)) {
        for (int i = 0; i < w->row_count; i++) {
            UiRect band;
            if (w->rows[i].choice < 0 || !textwin_row_band(w, drawn, i, &band) || !ui_hit(band, x, y))
                continue;
            target.active = 1;
            target.window = w->id;
            target.kind = w->kind;
            target.row = w->rows[i].choice;
            target.presses = 0;
            target.grace = w->choosing ? 0 : OPENING_GRACE;
            if (!ui_input_pending())
                step(w);
            return 1;
        }
        return 1;
    }
    if (w->waits_a && !ui_input_pending())
        press(KEY_A);
    return 1;
}
