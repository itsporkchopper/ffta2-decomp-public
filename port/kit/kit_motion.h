/* Keyed motion: short eased moves of whole-pixel values named by a key,
 * that never hold input back, and a reduced-motion switch that puts every
 * value at its target at once. The service of port/ui motion.h / motion.c
 * (motion_frame, motion_track, motion_fade, motion_set_reduced,
 * motion_reduced), with its state in a KitMotion the caller owns instead of
 * file-scope variables: one per screen, or one for the whole program.
 *
 * Driven by a frame count the caller passes (kit_motion_frame), not a
 * clock, so a capture at a given frame is the same on every run. A value is
 * named by a caller-chosen KEY (any int). The first call for a key, or one
 * after the key went unasked for more than KIT_MOTION_STALE frames, starts
 * at the target: nothing slides in from a stale place. All zero is a valid
 * KitMotion (frame 0, full motion, no keys). Every call takes NULL as a
 * no-op that answers as reduced motion would (the target, or 255 / 0). */
#ifndef PORT_KIT_MOTION_H
#define PORT_KIT_MOTION_H

#include "canvas.h"

enum {
    KIT_MOTION_SLOTS = 64,      /* keys kept; past that the least recently asked is reused (motion.c:6, :30-40) */
    KIT_MOTION_STALE = 8,       /* frames unasked after which a key starts afresh */
    KIT_MOTION_MAX_FRAMES = 32767, /* FRAMES above this counts as this (the kit's: keeps the ease in range) */
};

typedef struct {
    int used, key;
    int from, to;                  /* the move under way */
    unsigned long long start;      /* frame it began */
    unsigned long long seen;       /* last frame the key was asked for */
} KitMotionSlot;

typedef struct {
    KitMotionSlot slot[KIT_MOTION_SLOTS];
    unsigned long long now;        /* the frame being built */
    int reduced;
} KitMotion;

/* The frame being built: call once a frame before asking for values. */
void kit_motion_frame(KitMotion *m, unsigned long long frame);
/* Reduced motion: every tracked value is at its target at once, and a fade
 * is full at once. */
void kit_motion_set_reduced(KitMotion *m, int reduced);
int kit_motion_reduced(const KitMotion *m);

/* KEY's value, moving toward TARGET by an ease-out (1 - (1 - t)^2) over
 * FRAMES frames from where it was when the target last changed; whole
 * pixels, rounded toward where the move began so it never overshoots
 * (motion.c:46-73). FRAMES <= 0 is at TARGET at once. */
int kit_motion_track(KitMotion *m, int key, int target, int frames);

/* 0..255: rises to 255 over FRAMES frames once ON is set, back to 0 at once
 * when ON clears (a modal fades in, and is simply gone when it closes;
 * motion.c:75-93). */
int kit_motion_fade(KitMotion *m, int key, int on, int frames);

/* A list's selection bar that slides to R's row over 5 frames when the
 * selection moves, and jumps there with reduced motion: port/ui
 * ui_select_bar (widgets.c:87-93) on kit_select_bar. KEY names the list.
 * M NULL draws the bar at R. */
enum { KIT_SELECT_SLIDE_FRAMES = 5 };
void kit_select_bar_slide(Canvas *c, UiRect clip, KitMotion *m, int key, UiRect r, unsigned int rgba);

#endif
