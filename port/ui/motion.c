/* Frame-driven eased values (motion.h). */
#include "motion.h"

#include <stddef.h>

enum { SLOTS = 64, STALE = 8 }; /* frames unused after which a key starts afresh */

typedef struct {
    int used, key;
    int from, to;                  /* the move under way */
    unsigned long long start;      /* frame it began */
    unsigned long long seen;       /* last frame the key was asked for */
} Slot;

static Slot slots[SLOTS];
static unsigned long long now;
static int reduced;

void motion_frame(unsigned long long frame) { now = frame; }
void motion_set_reduced(int r) { reduced = r != 0; }
int motion_reduced(void) { return reduced; }

/* The key's slot; a fresh one (or the least recently seen) when it has
 * none, marked unused so the caller starts it at its target. */
static Slot *slot(int key)
{
    for (int i = 0; i < SLOTS; i++)
        if (slots[i].used && slots[i].key == key)
            return &slots[i];
    /* a free slot, else the one asked for longest ago */
    Slot *pick = NULL;
    for (int i = 0; i < SLOTS && !pick; i++)
        if (!slots[i].used)
            pick = &slots[i];
    if (!pick) {
        pick = &slots[0];
        for (int i = 1; i < SLOTS; i++)
            if (slots[i].seen < pick->seen)
                pick = &slots[i];
    }
    pick->used = 0;
    pick->key = key;
    return pick;
}

/* Ease-out (1 - (1 - t)^2) of the way from FROM to TO after ELAPSED of
 * FRAMES frames, rounded toward FROM so it never overshoots. */
static int ease(int from, int to, unsigned long long elapsed, int frames)
{
    if (frames <= 0 || elapsed >= (unsigned long long)frames)
        return to;
    long long left = (long long)frames - (long long)elapsed;
    long long span = (long long)frames * frames;
    long long done = span - left * left; /* (1 - (1 - t)^2) * frames^2 */
    return from + (int)((long long)(to - from) * done / span);
}

int motion_track(int key, int target, int frames)
{
    Slot *s = slot(key);
    /* unused, or not asked for for STALE frames: start at the target */
    if (!s->used || s->seen + STALE < now || reduced) {
        s->used = 1;
        s->from = s->to = target;
        s->start = now;
    } else if (target != s->to) {
        s->from = ease(s->from, s->to, now - s->start, frames);
        s->to = target;
        s->start = now;
    }
    s->seen = now;
    return ease(s->from, s->to, now - s->start, frames);
}

int motion_fade(int key, int on, int frames)
{
    Slot *s = slot(key);
    if (!on) {
        s->used = 1;
        s->from = s->to = 0;
        s->start = now;
        s->seen = now;
        return 0;
    }
    if (!s->used || s->seen + STALE < now || s->to != 255) {
        s->used = 1;
        s->from = reduced ? 255 : 0;
        s->to = 255;
        s->start = now;
    }
    s->seen = now;
    return reduced ? 255 : ease(s->from, s->to, now - s->start, frames);
}
