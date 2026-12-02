/* Keyed motion (kit_motion.h), after port/ui motion.c. */
#include "kit_motion.h"

#include <stddef.h>

#include "kit_widgets.h"

void kit_motion_frame(KitMotion *m, unsigned long long frame)
{
    if (m)
        m->now = frame;
}

void kit_motion_set_reduced(KitMotion *m, int reduced)
{
    if (m)
        m->reduced = reduced != 0;
}

int kit_motion_reduced(const KitMotion *m)
{
    return m ? m->reduced : 1;
}

/* The key's slot; a fresh one (or the least recently seen) when it has
 * none, marked unused so the caller starts it at its target (motion.c:23-44). */
static KitMotionSlot *slot(KitMotion *m, int key)
{
    for (int i = 0; i < KIT_MOTION_SLOTS; i++)
        if (m->slot[i].used && m->slot[i].key == key)
            return &m->slot[i];
    KitMotionSlot *pick = NULL;
    for (int i = 0; i < KIT_MOTION_SLOTS && !pick; i++)
        if (!m->slot[i].used)
            pick = &m->slot[i];
    if (!pick) {
        pick = &m->slot[0];
        for (int i = 1; i < KIT_MOTION_SLOTS; i++)
            if (m->slot[i].seen < pick->seen)
                pick = &m->slot[i];
    }
    pick->used = 0;
    pick->key = key;
    return pick;
}

/* Not asked for for more than STALE frames. The reference's seen + STALE <
 * now; written so a frame count near the top of its range cannot wrap. A
 * frame count that went back is not stale (as the reference). */
static int stale(const KitMotion *m, const KitMotionSlot *s)
{
    return m->now > s->seen && m->now - s->seen > KIT_MOTION_STALE;
}

/* Ease-out of the way from FROM to TO after ELAPSED of FRAMES frames,
 * rounded toward FROM (motion.c:46-56). FRAMES is capped so that
 * (TO - FROM) x FRAMES^2 stays inside long long. */
static int ease(int from, int to, unsigned long long elapsed, int frames)
{
    if (frames > KIT_MOTION_MAX_FRAMES)
        frames = KIT_MOTION_MAX_FRAMES;
    if (frames <= 0 || elapsed >= (unsigned long long)frames)
        return to;
    long long left = (long long)frames - (long long)elapsed;
    long long span = (long long)frames * frames;
    long long done = span - left * left;
    return (int)(from + ((long long)to - from) * done / span);
}

int kit_motion_track(KitMotion *m, int key, int target, int frames)
{
    if (!m)
        return target;
    KitMotionSlot *s = slot(m, key);
    /* unused, or not asked for lately: start at the target */
    if (!s->used || stale(m, s) || m->reduced) {
        s->used = 1;
        s->from = s->to = target;
        s->start = m->now;
    } else if (target != s->to) {
        s->from = ease(s->from, s->to, m->now - s->start, frames);
        s->to = target;
        s->start = m->now;
    }
    s->seen = m->now;
    return ease(s->from, s->to, m->now - s->start, frames);
}

int kit_motion_fade(KitMotion *m, int key, int on, int frames)
{
    if (!m)
        return on ? 255 : 0;
    KitMotionSlot *s = slot(m, key);
    if (!on) {
        s->used = 1;
        s->from = s->to = 0;
        s->start = s->seen = m->now;
        return 0;
    }
    if (!s->used || stale(m, s) || s->to != 255) {
        s->used = 1;
        s->from = m->reduced ? 255 : 0;
        s->to = 255;
        s->start = m->now;
    }
    s->seen = m->now;
    return m->reduced ? 255 : ease(s->from, s->to, m->now - s->start, frames);
}

void kit_select_bar_slide(Canvas *c, UiRect clip, KitMotion *m, int key, UiRect r, unsigned int rgba)
{
    r.y = kit_motion_track(m, key, r.y, KIT_SELECT_SLIDE_FRAMES);
    kit_select_bar(c, clip, r, rgba);
}
