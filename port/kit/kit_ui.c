#include "kit_ui.h"

#include <limits.h>
#include <stddef.h>

#include "kit_anim.h"
#include "kit_text.h"

int kit_ui_play(int sound)
{
    return sound > 0 ? kit_sound(sound) : 0;
}

/* Ticks from SINCE to NOW; 0 when NOW is before SINCE (a difference past
 * half the unsigned range is taken as going back). */
static int ticks_since(unsigned int now, unsigned int since)
{
    unsigned int d = now - since;
    return d > 0x7fffffffu ? 0 : (int)d;
}

static int clampi(long long v, long long lo, long long hi)
{
    return (int)(v < lo ? lo : v > hi ? hi : v);
}

static int inside(UiRect r, int x, int y)
{
    return r.w > 0 && r.h > 0 && x >= r.x && y >= r.y && (long long)x < (long long)r.x + r.w &&
           (long long)y < (long long)r.y + r.h;
}

/* ---- input ---- */

void kit_input_pointer(KitInput *in, int x, int y, int down, int wheel)
{
    if (!in)
        return;
    in->x = x;
    in->y = y;
    in->down = down != 0;
    in->wheel = wheel;
}

/* kit_key_repeat for a hold of H ticks; past 20 the count is folded into
 * its 4-tick cycle so any unsigned hold is answered. */
static int repeats_at(unsigned int h)
{
    if (h > 20)
        h = 17 + (h - 17) % 4;
    return kit_key_repeat((int)h);
}

void kit_input_step(KitInput *in, unsigned int held, unsigned int tick)
{
    if (!in)
        return;
    held &= KIT_KEY_ALL;
    /* Pad.c:53-58: right and down give way to left and up */
    if ((held & (KIT_KEY_LEFT | KIT_KEY_RIGHT)) == (KIT_KEY_LEFT | KIT_KEY_RIGHT))
        held &= ~(unsigned int)KIT_KEY_RIGHT;
    if ((held & (KIT_KEY_UP | KIT_KEY_DOWN)) == (KIT_KEY_UP | KIT_KEY_DOWN))
        held &= ~(unsigned int)KIT_KEY_DOWN;
    unsigned int prev = in->started ? in->held & KIT_KEY_ALL : 0;
    in->pressed = held & ~prev;
    in->released = prev & ~held;
    in->repeat = in->pressed;
    int back = in->started && tick - in->tick > 0x7fffffffu;
    if (!in->started || held != prev || back) {
        /* Pad.c:59-63, :83-86: a changed set restarts the repeat */
        in->since = tick;
    } else if (held) {
        unsigned int last = in->tick - in->since, now = tick - in->since;
        unsigned int lo = last + 1;
        if (now >= 8 && lo < now - 7)
            lo = now - 7; /* past 17 a repeat falls in every 4 ticks */
        for (unsigned int h = lo; h >= lo && h <= now; h++)
            if (repeats_at(h)) {
                in->repeat |= held & KIT_KEY_REPEATING;
                break;
            }
    }
    int down = in->down != 0, was = in->started && in->last_down;
    in->pointer_pressed = down && !was;
    in->pointer_released = !down && was;
    in->pointer_moved = in->started && (in->x != in->last_x || in->y != in->last_y);
    in->last_x = in->x;
    in->last_y = in->y;
    in->last_down = down;
    in->held = held;
    in->tick = tick;
    in->started = 1;
}

void kit_input_consume(KitInput *in, unsigned int keys)
{
    if (!in)
        return;
    in->pressed &= ~keys;
    in->repeat &= ~keys;
}

/* ---- menus ---- */

static int menu_count(const KitMenu *m)
{
    return m->count > 0 ? m->count : 0;
}

static int menu_cols(const KitMenu *m)
{
    return m->columns > 1 ? m->columns : 1;
}

static int menu_rows(const KitMenu *m)
{
    int n = menu_count(m), c = menu_cols(m);
    return n / c + (n % c != 0);
}

static int menu_visible(const KitMenu *m)
{
    int rows = menu_rows(m);
    return m->visible > 0 && m->visible < rows ? m->visible : rows;
}

/* Keep the selection's row in view, scrolling as little as needed, and
 * the view inside the rows. */
static void menu_scroll(KitMenu *m)
{
    int rows = menu_rows(m), vis = menu_visible(m), row = m->selected / menu_cols(m);
    if (row < m->first)
        m->first = row;
    if (row >= m->first + vis)
        m->first = row - vis + 1;
    m->first = clampi(m->first, 0, rows - vis > 0 ? rows - vis : 0);
}

static void menu_fix(KitMenu *m)
{
    int n = menu_count(m);
    if (n == 0) {
        m->selected = 0;
        m->first = 0;
        return;
    }
    m->selected = clampi(m->selected, 0, n - 1);
    int rows = menu_rows(m), vis = menu_visible(m);
    m->first = clampi(m->first, 0, rows - vis > 0 ? rows - vis : 0);
    menu_scroll(m);
}

void kit_menu_init(KitMenu *m, int count, int visible, int columns)
{
    if (!m)
        return;
    *m = (KitMenu){0};
    m->count = count;
    m->visible = visible;
    m->columns = columns;
    m->wrap = 1;
    m->hover = -1;
    menu_fix(m);
}

void kit_menu_select(KitMenu *m, int item)
{
    if (!m)
        return;
    m->selected = item;
    m->latch = 0;
    menu_fix(m);
}

int kit_menu_rows(const KitMenu *m)
{
    return m ? menu_rows(m) : 0;
}

int kit_menu_disabled(const KitMenu *m, int item)
{
    if (!m || item < 0 || item >= menu_count(m))
        return 0;
    if (item < 64 && ((m->disabled_bits >> item) & 1))
        return 1;
    return m->disabled && m->disabled(m->user, item) != 0;
}

int kit_menu_item_at(const KitMenu *m, int x, int y)
{
    if (!m)
        return -1;
    KitMenu v = *m;
    menu_fix(&v);
    int n = menu_count(&v), cols = menu_cols(&v), vis = menu_visible(&v);
    if (n == 0)
        return -1;
    if (v.rect) {
        long long lo = (long long)v.first * cols, hi = lo + (long long)vis * cols;
        for (long long i = lo; i < hi && i < n; i++)
            if (inside(v.rect(v.user, (int)i), x, y))
                return (int)i;
        return -1;
    }
    if (v.hits) {
        int lim = v.hit_count < n ? v.hit_count : n;
        for (int i = 0; i < lim; i++)
            if (inside(v.hits[i], x, y))
                return i;
        return -1;
    }
    if (v.row_h > 0 && inside(v.area, x, y)) {
        int cw = v.area.w / cols;
        if (cw <= 0)
            return -1;
        long long r = ((long long)y - v.area.y) / v.row_h, c = ((long long)x - v.area.x) / cw;
        if (r >= vis || c >= cols)
            return -1;
        long long item = (v.first + r) * cols + c;
        return item < n ? (int)item : -1;
    }
    return -1;
}

/* Back up a row at a time while INDEX is past the last item
 * (UiList_BacktrackRowsPastItemEnd.c:8-31). */
static int backtrack(long long index, int cols, int n)
{
    while (index >= n && index - cols >= 0)
        index -= cols;
    return index < n ? (int)index : n - 1;
}

/* Item index of row R, column C (past INT_MAX on a huge grid; backtrack
 * brings it back). */
static long long cell(int r, int cols, int c)
{
    return (long long)r * cols + c;
}

static void menu_vertical(KitMenu *m, int dir, int fresh)
{
    int n = menu_count(m), cols = menu_cols(m), rows = menu_rows(m), vis = menu_visible(m);
    int r = m->selected / cols, c = m->selected % cols;
    if (dir < 0) {
        if (r > 0) {
            m->selected -= cols;
        } else if (m->wrap && fresh && rows > 1) {
            /* Obj_ProcessListInput.c:232-238; UiList_UpdateNavigation.c:251-256 */
            m->first = rows - vis;
            m->selected = backtrack(cell(rows - 1, cols, c), cols, n);
        }
    } else {
        if ((long long)m->selected + cols < n) {
            m->selected += cols;
        } else if (m->wrap && fresh && rows > 1) {
            /* Obj_ProcessListInput.c:262-268; UiList_UpdateNavigation.c:272-276 */
            m->first = 0;
            m->selected = c;
        }
    }
}

static void menu_horizontal(KitMenu *m, int dir, int fresh)
{
    int n = menu_count(m), cols = menu_cols(m);
    int r = m->selected / cols, c = m->selected % cols;
    if (dir < 0) {
        if (c > 0) {
            m->selected--;
        } else if (m->wrap && fresh) {
            /* to the row's last column, then left to an item
             * (UiList_UpdateNavigation.c:298-316) */
            long long i = cell(r, cols, cols - 1);
            m->selected = i < n ? (int)i : n - 1;
        }
    } else {
        if (c < cols - 1) {
            if (m->selected + 1 < n)
                m->selected++;
            else if (m->wrap)
                m->selected = r * cols; /* past the end of a short row (:329-333) */
        } else if (m->wrap && fresh) {
            m->selected = r * cols; /* :324-327 */
        }
    }
}

static void menu_page(KitMenu *m, int dir, int fresh)
{
    int n = menu_count(m), cols = menu_cols(m), rows = menu_rows(m), vis = menu_visible(m);
    int r = m->selected / cols, c = m->selected % cols, cr = r - m->first;
    if (dir < 0) {
        if (m->first > 0) {
            /* Obj_ProcessListInput.c:171-174; UiList_UpdateNavigation.c:194-199 */
            m->first = m->first > vis ? m->first - vis : 0;
            r = m->first + cr;
        } else if (r > 0) {
            r = 0; /* Obj_ProcessListInput.c:175-178; UiList_UpdateNavigation.c:200-202 */
        } else if (m->wrap && fresh && rows > 1) {
            m->first = rows - vis; /* :179-184; :203-206 */
            r = rows - 1;
        } else {
            return;
        }
    } else {
        if ((long long)m->first + vis < rows) {
            /* Obj_ProcessListInput.c:189-193; UiList_UpdateNavigation.c:218-223 */
            m->first = m->first + vis < rows - vis ? m->first + vis : rows - vis;
            r = m->first + cr;
        } else if (r < rows - 1 && (long long)(rows - 1) * cols + c < n) {
            r = rows - 1; /* :194-197; :225-227 */
        } else if (m->wrap && fresh && rows > 1) {
            m->first = 0; /* :198-203; :228-231 */
            r = 0;
        } else {
            return;
        }
    }
    m->selected = backtrack(cell(r, cols, c), cols, n);
}

static void menu_wheel(KitMenu *m, int steps)
{
    int n = menu_count(m), cols = menu_cols(m), rows = menu_rows(m);
    int r = m->selected / cols, c = m->selected % cols;
    long long to = (long long)r + steps;
    r = clampi(to, 0, rows - 1);
    m->selected = backtrack(cell(r, cols, c), cols, n);
}

KitMenuEvent kit_menu_step(KitMenu *m, const KitInput *in)
{
    KitMenuEvent ev = {0, 0, 0, 0, 0, -1, KIT_UI_NO_SOUND};
    if (!m)
        return ev;
    menu_fix(m);
    int n = menu_count(m), cols = menu_cols(m);
    int old_sel = m->selected, old_first = m->first;
    int confirm = 0, cancel = 0;
    unsigned int pressed = in ? in->pressed : 0, repeat = in ? in->repeat : 0;
    if (in) {
        int h = kit_menu_item_at(m, in->x, in->y);
        m->hover = h;
        if (in->pointer_pressed) {
            m->latch = 0;
            m->outside = h < 0;
        }
        if (in->down && h >= 0) {
            m->outside = 0;
            if (h != m->selected) {
                /* a touch selects (UiList_UpdateNavigation.c:83-97) */
                m->selected = h;
                m->latch = 1;
            }
        } else if (!in->down && !in->pointer_released && m->hover_selects && in->pointer_moved && h >= 0 &&
                   h != m->selected) {
            m->selected = h;
        }
        if (in->pointer_released) {
            /* UiList_UpdateNavigation.c:100-121 */
            if (h >= 0) {
                if (!m->latch && h == m->selected)
                    confirm = 1;
            } else if (m->outside && m->outside_cancel) {
                cancel = 1;
            }
            m->latch = 0;
            m->outside = 0;
        }
        if (m->selected != old_sel) {
            menu_scroll(m);
            goto moved;
        }
    }
    if (confirm || (pressed & KIT_KEY_CONFIRM)) {
        if (n > 0) {
            ev.item = m->selected;
            if (kit_menu_disabled(m, m->selected)) {
                ev.refused = 1;
                ev.sound = KIT_SOUND_ERROR;
            } else {
                ev.confirmed = 1;
                ev.sound = KIT_SOUND_CONFIRM;
            }
        }
        goto done;
    }
    if (cancel || (pressed & KIT_KEY_CANCEL)) {
        ev.cancelled = 1;
        ev.sound = KIT_SOUND_CANCEL;
        goto done;
    }
    if (n > 1) {
        if (repeat & (KIT_KEY_PAGE_PREV | KIT_KEY_PAGE_NEXT)) {
            int dir = repeat & KIT_KEY_PAGE_PREV ? -1 : 1;
            menu_page(m, dir, (pressed & (dir < 0 ? KIT_KEY_PAGE_PREV : KIT_KEY_PAGE_NEXT)) != 0);
        } else {
            if (repeat & (KIT_KEY_UP | KIT_KEY_DOWN)) {
                int dir = repeat & KIT_KEY_UP ? -1 : 1;
                menu_vertical(m, dir, (pressed & (dir < 0 ? KIT_KEY_UP : KIT_KEY_DOWN)) != 0);
            }
            if (m->selected == old_sel && cols > 1 && (repeat & (KIT_KEY_LEFT | KIT_KEY_RIGHT))) {
                int dir = repeat & KIT_KEY_LEFT ? -1 : 1;
                menu_horizontal(m, dir, (pressed & (dir < 0 ? KIT_KEY_LEFT : KIT_KEY_RIGHT)) != 0);
            }
            if (m->selected == old_sel && in && in->wheel && !(repeat & (KIT_KEY_UP | KIT_KEY_DOWN | KIT_KEY_LEFT | KIT_KEY_RIGHT)))
                menu_wheel(m, in->wheel);
        }
        menu_scroll(m);
    }
    if (cols == 1 && m->selected == old_sel && m->first == old_first && !(repeat & (KIT_KEY_UP | KIT_KEY_DOWN)))
        ev.side = repeat & KIT_KEY_LEFT ? -1 : repeat & KIT_KEY_RIGHT ? 1 : 0;
    if (m->selected == old_sel && m->first == old_first)
        goto done;
moved:
    ev.moved = 1;
    ev.sound = KIT_SOUND_MOVE;
done:
    ev.item = n > 0 ? m->selected : -1;
    return ev;
}

void kit_menu_fill_list(const KitMenu *m, KitList *list)
{
    if (!m || !list)
        return;
    KitMenu v = *m;
    menu_fix(&v);
    int n = menu_count(&v);
    list->selected = n > 0 ? v.selected : -1;
    list->first = clampi((long long)v.first * menu_cols(&v), 0, INT_MAX);
    list->visible = menu_visible(&v);
}

void kit_menu_fill_rows(const KitMenu *m, KitRow *rows, int count)
{
    if (!m || !rows)
        return;
    for (int i = 0; i < count; i++)
        rows[i].disabled = kit_menu_disabled(m, i);
}

/* ---- window state ---- */

/* The window curve at ELAPSED ticks; kit_window_scale settles within 6
 * ticks either way, so ELAPSED is capped before it multiplies. */
static int window_curve(int elapsed, int closing)
{
    return kit_window_scale(elapsed > 64 ? 64 : elapsed, closing);
}

int kit_window_state_scale(const KitWindowState *w, unsigned int tick)
{
    if (!w)
        return 0;
    switch (w->phase) {
    case KIT_WINDOW_OPENING:
        return window_curve(ticks_since(tick, w->start), 0);
    case KIT_WINDOW_OPEN:
        return 0x1000;
    case KIT_WINDOW_CLOSING:
        return window_curve(ticks_since(tick, w->start), 1);
    default:
        return 0;
    }
}

int kit_window_state_open(KitWindowState *w, unsigned int tick)
{
    if (!w || w->phase == KIT_WINDOW_OPEN || w->phase == KIT_WINDOW_OPENING)
        return KIT_UI_NO_SOUND;
    int e = 0;
    if (w->phase == KIT_WINDOW_CLOSING) {
        /* the opening step at or under the present scale */
        int s = kit_window_state_scale(w, tick);
        while (e < 64 && window_curve(e + 1, 0) <= s && window_curve(e + 1, 0) < 0x1000)
            e++;
    }
    w->phase = KIT_WINDOW_OPENING;
    w->start = tick - (unsigned int)e;
    return KIT_SOUND_WINDOW_OPEN;
}

int kit_window_state_close(KitWindowState *w, unsigned int tick)
{
    if (!w || (w->phase != KIT_WINDOW_OPEN && w->phase != KIT_WINDOW_OPENING))
        return KIT_UI_NO_SOUND;
    int e = 0;
    if (w->phase == KIT_WINDOW_OPENING) {
        int s = kit_window_state_scale(w, tick);
        while (e < 64 && window_curve(e, 1) > s)
            e++;
    }
    w->phase = KIT_WINDOW_CLOSING;
    w->start = tick - (unsigned int)e;
    return KIT_SOUND_WINDOW_CLOSE;
}

int kit_window_state_step(KitWindowState *w, unsigned int tick)
{
    if (!w)
        return 0;
    if (w->phase == KIT_WINDOW_OPENING && kit_window_state_scale(w, tick) >= 0x1000) {
        w->phase = KIT_WINDOW_OPEN;
        return 1;
    }
    if (w->phase == KIT_WINDOW_CLOSING && kit_window_state_scale(w, tick) <= 0) {
        w->phase = KIT_WINDOW_CLOSED;
        return 1;
    }
    return 0;
}

int kit_window_state_drawn(const KitWindowState *w, unsigned int tick)
{
    return kit_window_state_scale(w, tick) > 0;
}

int kit_window_state_content(const KitWindowState *w)
{
    return w && w->phase == KIT_WINDOW_OPEN;
}

int kit_window_state_frame(const KitWindowState *w, unsigned int tick, KitFrame *f)
{
    int s = kit_window_state_scale(w, tick);
    if (f)
        f->scale = s;
    return s > 0;
}

/* ---- easing ---- */

int kit_ease(int ease, int k, int d)
{
    if (d <= 0 || k >= d)
        return 4096;
    if (k <= 0)
        return 0;
    long long t = (long long)k * 4096 / d, u = 4096 - t;
    switch (ease) {
    case KIT_EASE_IN:
        return (int)(t * t / 4096);
    case KIT_EASE_OUT:
        return (int)(4096 - u * u / 4096);
    case KIT_EASE_IN_OUT:
        return (int)(t < 2048 ? 2 * t * t / 4096 : 4096 - 2 * u * u / 4096);
    case KIT_EASE_BACK: {
        /* 1 + c3 (t - 1)^3 + c1 (t - 1)^2, c1 = 1.70158 (6970 fx12), c3 = c1 + 1 */
        long long v = t - 4096;
        return (int)(4096 + 11066 * v * v * v / (4096LL * 4096 * 4096) +6970 * v * v / 4096 / 4096);
    }
    case KIT_EASE_GAME_OUT:
    case KIT_EASE_GAME_IN: {
        /* kit_sequence_tween's share of a 4096 move: flag 1 is the offset
         * still to go (sine arrival), flag 2 the offset gone (1 - cosine). */
        int x = 0, kk = k, dd = d;
        if (d > 4096)
            kk = (int)t, dd = 4096;
        kit_sequence_tween(ease == KIT_EASE_GAME_OUT ? 1 : 2, kk, dd, 4096, 0, &x, NULL, NULL);
        return ease == KIT_EASE_GAME_OUT ? 4096 - x : x;
    }
    default:
        return (int)t;
    }
}

void kit_tween_start(KitTween *t, int from, int to, unsigned int tick, int duration, int ease)
{
    if (!t)
        return;
    t->from = from;
    t->to = to;
    t->start = tick;
    t->duration = duration;
    t->ease = ease;
}

int kit_tween_value(const KitTween *t, unsigned int tick)
{
    if (!t)
        return 0;
    int e = ticks_since(tick, t->start);
    if (t->duration <= 0 || e >= t->duration)
        return t->to;
    long long p = kit_ease(t->ease, e, t->duration);
    return clampi(t->from + ((long long)t->to - t->from) * p / 4096, INT_MIN, INT_MAX);
}

int kit_tween_done(const KitTween *t, unsigned int tick)
{
    return !t || t->duration <= 0 || ticks_since(tick, t->start) >= t->duration;
}

void kit_tween_retarget(KitTween *t, int to, unsigned int tick)
{
    if (!t)
        return;
    t->from = kit_tween_value(t, tick);
    t->to = to;
    t->start = tick;
}

/* ---- typewriter ---- */

static int page_units(const KitTypewriter *t)
{
    if (!t->units || t->page < 0 || t->page >= t->pages)
        return 0;
    return t->units[t->page] > 0 ? t->units[t->page] : 0;
}

/* Glyphs shown at reveal clock CLOCK, at most the page's. */
static int shown(const KitTypewriter *t, int clock)
{
    int n = kit_reveal(clock, t->delay != 0), u = page_units(t);
    return n < u ? n : u;
}

static int page_complete(const KitTypewriter *t)
{
    return kit_reveal(t->clock, t->delay != 0) >= page_units(t);
}

void kit_typewriter_init(KitTypewriter *t, const int *units, int pages, unsigned int tick)
{
    if (!t)
        return;
    *t = (KitTypewriter){0};
    t->units = units;
    t->pages = units && pages > 0 ? pages : 0;
    t->delay = 1;
    t->fast = 4;
    t->page_gap = 10;
    t->auto_ticks = 0;
    t->tick = tick;
    t->state = t->pages > 0 ? KIT_TYPEWRITER_REVEAL : KIT_TYPEWRITER_DONE;
}

static void typewriter_next(KitTypewriter *t, KitTypewriterEvent *ev)
{
    if (t->page + 1 < t->pages) {
        t->page++;
        t->clock = 0;
        t->wait = 0;
        t->heard = 0;
        t->state = t->page_gap > 0 ? KIT_TYPEWRITER_GAP : KIT_TYPEWRITER_REVEAL;
        ev->advanced = 1;
    } else {
        t->state = KIT_TYPEWRITER_DONE;
        ev->finished = 1;
    }
}

KitTypewriterEvent kit_typewriter_step(KitTypewriter *t, const KitInput *in, unsigned int tick)
{
    KitTypewriterEvent ev = {0, 0, 0, KIT_UI_NO_SOUND};
    if (!t)
        return ev;
    int dt = ticks_since(tick, t->tick);
    if (dt > 3600)
        dt = 3600;
    t->tick = tick;
    if (t->pages <= 0 || !t->units || t->page < 0 || t->page >= t->pages) {
        t->state = KIT_TYPEWRITER_DONE;
        return ev;
    }
    int go = in && ((in->pressed & KIT_KEY_CONFIRM) || in->pointer_pressed ||
                    (t->cancel_advances && (in->pressed & KIT_KEY_CANCEL)));
    int hold = in && (in->held & KIT_KEY_CONFIRM);
    switch (t->state) {
    case KIT_TYPEWRITER_GAP:
        t->wait = clampi((long long)t->wait + dt, 0, INT_MAX);
        if (t->wait >= t->page_gap) {
            t->state = KIT_TYPEWRITER_REVEAL;
            t->clock = 0;
            t->wait = 0;
            t->heard = 0;
        }
        break;
    case KIT_TYPEWRITER_REVEAL: {
        int u = page_units(t);
        /* the clock never needs to pass the page's last glyph */
        int full = clampi(2LL * u, 0, INT_MAX);
        if (go) {
            t->clock = full;
        } else {
            long long add = (long long)dt * (hold ? (t->fast > 0 ? t->fast : 4) : 1);
            t->clock = clampi((long long)t->clock + add, 0, full);
        }
        int now_shown = shown(t, t->clock);
        if (t->glyph_sound && now_shown > t->heard)
            ev.sound = KIT_SOUND_GLYPH;
        t->heard = now_shown;
        if (go || t->clock >= full || page_complete(t)) {
            t->state = KIT_TYPEWRITER_WAIT;
            t->wait = 0;
            ev.revealed = 1;
        }
        break;
    }
    case KIT_TYPEWRITER_WAIT:
        if (t->auto_ticks > 0) {
            t->wait = clampi((long long)t->wait + dt, 0, INT_MAX);
            if (t->wait >= t->auto_ticks)
                typewriter_next(t, &ev);
        } else if (go) {
            typewriter_next(t, &ev);
        }
        break;
    default:
        t->state = KIT_TYPEWRITER_DONE;
        break;
    }
    return ev;
}

int kit_typewriter_reveal(const KitTypewriter *t)
{
    if (!t)
        return -1;
    switch (t->state) {
    case KIT_TYPEWRITER_GAP:
        return 0;
    case KIT_TYPEWRITER_REVEAL:
        return shown(t, t->clock);
    default:
        return -1;
    }
}

void kit_typewriter_fill_message(const KitTypewriter *t, KitMessage *m)
{
    if (!t || !m)
        return;
    m->reveal = kit_typewriter_reveal(t);
    m->more = t->state == KIT_TYPEWRITER_WAIT && t->auto_ticks <= 0;
    m->page = t->page > 0 ? t->page : 0;
    m->tick = t->tick;
}

int kit_typewriter_measure(const unsigned char *text, int length, int *units, int max)
{
    if (!text || length <= 0 || !units || max <= 0)
        return 0;
    KitTextStyle st = kit_text_style(KIT_INK_MESSAGE, KIT_LEFT);
    KitTextInfo info = kit_text_measure(text, length, UI_W, &st);
    int pages = info.pages < max ? info.pages : max;
    for (int p = 0; p < pages; p++) {
        st.page = p;
        info = kit_text_measure(text, length, UI_W, &st);
        units[p] = info.units;
    }
    return pages > 0 ? pages : 0;
}

/* ---- counters ---- */

static long counter_clamp(long v)
{
    return v < -KIT_COUNTER_LIMIT ? -KIT_COUNTER_LIMIT : v > KIT_COUNTER_LIMIT ? KIT_COUNTER_LIMIT : v;
}

void kit_counter_set(KitCounter *c, long value)
{
    if (!c)
        return;
    c->from = c->to = counter_clamp(value);
    c->counting = 0;
}

long kit_counter_value(const KitCounter *c, unsigned int tick)
{
    if (!c)
        return 0;
    long from = counter_clamp(c->from), to = counter_clamp(c->to);
    if (!c->counting)
        return to;
    int e = ticks_since(tick, c->start);
    return kit_count_step(from, to, e > 64 ? 64 : e);
}

void kit_counter_to(KitCounter *c, long target, unsigned int tick)
{
    if (!c)
        return;
    long now = kit_counter_value(c, tick);
    c->from = now;
    c->to = counter_clamp(target);
    c->start = tick;
    c->counting = c->to != now;
}

int kit_counter_done(const KitCounter *c, unsigned int tick)
{
    return !c || !c->counting || kit_counter_value(c, tick) == counter_clamp(c->to);
}

int kit_counter_step(KitCounter *c, unsigned int tick)
{
    if (!c || !c->counting || kit_counter_value(c, tick) != counter_clamp(c->to))
        return KIT_UI_NO_SOUND;
    c->from = c->to = counter_clamp(c->to);
    c->counting = 0;
    return KIT_SOUND_COUNT_DONE;
}

/* ---- stack ---- */

static int stack_count(const KitStack *s)
{
    return s->count < 0 ? 0 : s->count > KIT_STACK_MAX ? KIT_STACK_MAX : s->count;
}

int kit_stack_push(KitStack *s, void *user, unsigned int tick, int *sound)
{
    if (sound)
        *sound = KIT_UI_NO_SOUND;
    if (!s)
        return -1;
    int n = stack_count(s);
    if (n >= KIT_STACK_MAX)
        return -1;
    KitStackEntry *e = &s->entry[n];
    *e = (KitStackEntry){{KIT_WINDOW_CLOSED, 0}, user, 0};
    int snd = kit_window_state_open(&e->window, tick);
    if (sound)
        *sound = snd;
    s->count = n + 1;
    return n;
}

int kit_stack_pop(KitStack *s, unsigned int tick)
{
    if (!s)
        return KIT_UI_NO_SOUND;
    for (int i = stack_count(s) - 1; i >= 0; i--) {
        KitStackEntry *e = &s->entry[i];
        if (e->popped)
            continue;
        e->popped = 1;
        int snd = kit_window_state_close(&e->window, tick);
        if (e->window.phase != KIT_WINDOW_CLOSING)
            e->window.phase = KIT_WINDOW_CLOSED; /* never opened: gone at the next step */
        return snd;
    }
    return KIT_UI_NO_SOUND;
}

int kit_stack_step(KitStack *s, unsigned int tick)
{
    if (!s)
        return 0;
    int n = stack_count(s), kept = 0, removed = 0;
    for (int i = 0; i < n; i++) {
        KitStackEntry e = s->entry[i];
        kit_window_state_step(&e.window, tick);
        if (e.popped && e.window.phase == KIT_WINDOW_CLOSED) {
            removed++;
            continue;
        }
        s->entry[kept++] = e;
    }
    s->count = kept;
    return removed;
}

KitStackEntry *kit_stack_top(KitStack *s)
{
    if (!s)
        return NULL;
    int n = stack_count(s);
    return n > 0 ? &s->entry[n - 1] : NULL;
}

int kit_stack_input(const KitStack *s)
{
    if (!s)
        return -1;
    int n = stack_count(s);
    if (n == 0)
        return -1;
    const KitStackEntry *e = &s->entry[n - 1];
    return !e->popped && e->window.phase == KIT_WINDOW_OPEN ? n - 1 : -1;
}

/* ---- focus ---- */

int kit_focus_neighbor(const UiRect *rects, int count, int current, int key)
{
    if (!rects || count <= 0 || current < 0 || current >= count)
        return current;
    if (key != KIT_KEY_UP && key != KIT_KEY_DOWN && key != KIT_KEY_LEFT && key != KIT_KEY_RIGHT)
        return current;
    UiRect o = rects[current];
    long long ox = 2LL * o.x + o.w, oy = 2LL * o.y + o.h, best_score = LLONG_MAX;
    int best = current;
    for (int i = 0; i < count; i++) {
        UiRect r = rects[i];
        if (i == current || r.w <= 0 || r.h <= 0)
            continue;
        long long dx = 2LL * r.x + r.w - ox, dy = 2LL * r.y + r.h - oy, along, across;
        switch (key) {
        case KIT_KEY_UP: along = -dy, across = dx; break;
        case KIT_KEY_DOWN: along = dy, across = dx; break;
        case KIT_KEY_LEFT: along = -dx, across = dy; break;
        default: along = dx, across = dy; break;
        }
        if (along <= 0)
            continue;
        long long score = along + 2 * (across < 0 ? -across : across);
        if (score < best_score) {
            best_score = score;
            best = i;
        }
    }
    return best;
}

KitMenuEvent kit_focus_step(KitFocus *f, const KitInput *in)
{
    KitMenuEvent ev = {0, 0, 0, 0, 0, -1, KIT_UI_NO_SOUND};
    if (!f)
        return ev;
    int n = f->rects && f->count > 0 ? f->count : 0;
    f->current = n > 0 ? clampi(f->current, 0, n - 1) : 0;
    int old = f->current, confirm = 0;
    unsigned int pressed = in ? in->pressed : 0, repeat = in ? in->repeat : 0;
    if (in && n > 0) {
        int h = -1;
        for (int i = 0; i < n && h < 0; i++)
            if (inside(f->rects[i], in->x, in->y))
                h = i;
        if (in->pointer_pressed)
            f->latch = 0;
        if (in->down && h >= 0 && h != f->current) {
            f->current = h;
            f->latch = 1;
        }
        if (in->pointer_released) {
            if (h >= 0 && !f->latch && h == f->current)
                confirm = 1;
            f->latch = 0;
        }
    }
    if (f->current == old) {
        if (confirm || (pressed & KIT_KEY_CONFIRM)) {
            if (n > 0) {
                ev.confirmed = 1;
                ev.sound = KIT_SOUND_CONFIRM;
            }
        } else if (pressed & KIT_KEY_CANCEL) {
            ev.cancelled = 1;
            ev.sound = KIT_SOUND_CANCEL;
        } else {
            static const int keys[4] = {KIT_KEY_UP, KIT_KEY_DOWN, KIT_KEY_LEFT, KIT_KEY_RIGHT};
            for (int k = 0; k < 4; k++)
                if (repeat & (unsigned int)keys[k]) {
                    f->current = kit_focus_neighbor(f->rects, n, f->current, keys[k]);
                    break;
                }
        }
    }
    if (f->current != old) {
        ev.moved = 1;
        ev.sound = KIT_SOUND_MOVE;
    }
    ev.item = n > 0 ? f->current : -1;
    return ev;
}
