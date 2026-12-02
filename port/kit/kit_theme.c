/* Themes: see kit_theme.h. */
#include "kit_theme.h"

#include <string.h>

#include "kit_draw.h"

/* Font blocks by what they look like (font.md): 0 pale on dark red, 4
 * grey, 8 and 18 dark brown (for the parchment of the message frame), 9
 * the selected orange, 12 teal, 14 bright cyan, 15 gold, 16 pale blue, 17
 * pale with a black outline. */
static const KitTheme themes[KIT_THEME_COUNT] = {
    {"game", KIT_FRAME_FRAMED, KIT_FRAME_LIST, -1, 0, 0, {0, 9, 12, 15, 4}, 0, 0,
     {UI_RGBA(28, 32, 48, 255), UI_RGBA(44, 52, 72, 255)}, UI_RGBA(16, 14, 20, 208),
     UI_RGBA(88, 192, 72, 255), UI_RGBA(40, 48, 32, 255), UI_RGBA(227, 195, 121, 255), 16},
    {"field", KIT_FRAME_FRAMED, KIT_FRAME_LIST, 0, 0, 0, {0, 9, 12, 15, 4}, 0, 0,
     {UI_RGBA(36, 56, 44, 255), UI_RGBA(20, 32, 28, 255)}, UI_RGBA(12, 20, 16, 208),
     UI_RGBA(120, 200, 96, 255), UI_RGBA(28, 44, 32, 255), UI_RGBA(203, 203, 138, 255), 16},
    {"dusk", KIT_FRAME_FULL, KIT_FRAME_FULL, -1, UI_RGBA(64, 60, 128, 255), 0, {16, 14, 14, 15, 4}, 1, 0,
     {UI_RGBA(20, 18, 44, 255), UI_RGBA(56, 36, 72, 255)}, UI_RGBA(10, 8, 28, 216),
     UI_RGBA(48, 243, 243, 255), UI_RGBA(24, 32, 56, 255), UI_RGBA(203, 227, 219, 255), 20},
    {"glass", KIT_FRAME_FULL, KIT_FRAME_FULL, -1, UI_RGBA(28, 40, 56, 255), 21, {17, 9, 15, 15, 4}, 1, 0,
     {UI_RGBA(24, 40, 56, 255), UI_RGBA(72, 96, 112, 255)}, UI_RGBA(0, 0, 0, 144),
     UI_RGBA(251, 227, 138, 255), UI_RGBA(0, 0, 0, 160), UI_RGBA(255, 255, 255, 200), 10},
    {"paper", KIT_FRAME_FULL, KIT_FRAME_LIST_MIRROR, -1, UI_RGBA(232, 208, 156, 255), 0, {8, 2, 3, 18, 19}, 0, 0,
     {UI_RGBA(196, 168, 120, 255), UI_RGBA(150, 120, 84, 255)}, UI_RGBA(56, 24, 8, 216),
     UI_RGBA(203, 113, 81, 255), UI_RGBA(56, 24, 8, 255), UI_RGBA(113, 32, 16, 255), 12},
};

static const KitTheme *current;

const KitTheme *kit_theme(int index)
{
    return &themes[index >= 0 && index < KIT_THEME_COUNT ? index : KIT_THEME_GAME];
}

const KitTheme *kit_theme_named(const char *name)
{
    for (int i = 0; name && i < KIT_THEME_COUNT; i++)
        if (strcmp(name, themes[i].name) == 0)
            return &themes[i];
    return NULL;
}

void kit_theme_set(const KitTheme *theme)
{
    current = theme;
}

const KitTheme *kit_theme_current(void)
{
    return current ? current : &themes[KIT_THEME_GAME];
}

static const KitTheme *of(const KitTheme *t)
{
    return t ? t : kit_theme_current();
}

static int role_ink(const KitTheme *t, KitRole role)
{
    return t->ink[role >= 0 && role < KIT_ROLE_COUNT ? role : KIT_ROLE_BODY];
}

KitFrame kit_theme_frame(const KitTheme *t)
{
    t = of(t);
    KitFrame f = kit_frame_default();
    f.palette = t->palette;
    f.color = t->color;
    f.alpha = t->alpha;
    return f;
}

KitTextStyle kit_theme_text(const KitTheme *t, KitRole role, int align)
{
    t = of(t);
    KitTextStyle s = kit_text_style(role_ink(t, role), align);
    s.shadow = t->shadow;
    s.shadow_color = t->shadow_color;
    return s;
}

KitBox kit_theme_box(const KitTheme *t)
{
    t = of(t);
    KitBox b;
    memset(&b, 0, sizeof b);
    b.style = t->window;
    b.frame = kit_theme_frame(t);
    b.reveal = -1;
    b.open = -1;
    b.ink = role_ink(t, KIT_ROLE_BODY);
    return b;
}

KitList kit_theme_list(const KitTheme *t)
{
    t = of(t);
    KitList l;
    memset(&l, 0, sizeof l);
    l.style = t->list;
    l.frame = kit_theme_frame(t);
    l.selected = -1;
    l.scrollbar = 1;
    return l;
}

KitHints kit_theme_hints(const KitTheme *t)
{
    t = of(t);
    KitHints h;
    memset(&h, 0, sizeof h);
    h.device = UI_DEVICE_GAMEPAD;
    h.pad = UI_PAD_DS;
    h.band = t->band;
    h.ink = role_ink(t, KIT_ROLE_BODY);
    h.align = KIT_RIGHT;
    return h;
}

void kit_theme_backdrop(Canvas *c, UiRect clip, UiRect r, const KitTheme *t)
{
    t = of(t);
    kit_gradient(c, clip, r, t->backdrop[0], t->backdrop[1], 0, 1);
}

UiRect kit_theme_window(Canvas *c, UiRect clip, UiRect r, const char *heading, const KitTheme *t)
{
    t = of(t);
    KitFrame f = kit_theme_frame(t);
    kit_frame(c, clip, r, t->window, &f);
    UiRect content = kit_frame_content(r, t->window);
    /* (a content box this far down is off the canvas; its edges would pass
     * the int range) */
    if (heading && content.h > 20 && content.w > 0 && content.y <= 2147483647 - 20) {
        KitTextStyle s = kit_theme_text(t, KIT_ROLE_TITLE, KIT_LEFT);
        kit_text_markup(c, clip, (UiRect){content.x, content.y, content.w, 16}, heading, &s);
        kit_divider(c, clip, content.x, content.y + 17, content.w, t->accent);
        content.y += 20, content.h -= 20;
    }
    return content;
}

void kit_theme_gauge(Canvas *c, UiRect clip, UiRect r, int value, int max, const KitTheme *t)
{
    t = of(t);
    kit_gauge(c, clip, r, value, max, t->gauge_fill, t->gauge_track);
}
