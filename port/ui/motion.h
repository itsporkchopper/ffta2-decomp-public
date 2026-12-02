/* Motion for the one-screen kit (docs/superpowers/specs/
 * 2026-12-01-onescreen-ui-design.md "Motion"): short eased transitions in
 * whole logical pixels that never hold input back, off with reduced
 * motion. Driven by the frame count (ui_vblank), not the wall clock, so a
 * capture at a given frame is the same on every run.
 *
 * A tracked value is named by a caller-chosen KEY (any int; views use
 * their own small ranges). The first call for a key, or a call after the
 * key went unused for more than 8 frames, starts at the target: nothing
 * slides in from a stale place. */
#ifndef PORT_UI_MOTION_H
#define PORT_UI_MOTION_H

/* The frame being built (ui_vblank calls it before the views). */
void motion_frame(unsigned long long frame);

/* Reduced motion: every tracked value is at its target at once. */
void motion_set_reduced(int reduced);
int motion_reduced(void);

/* KEY's value, moving toward TARGET by an ease-out over FRAMES frames from
 * where it was when the target last changed. Whole pixels. */
int motion_track(int key, int target, int frames);

/* 0..255: rises to 255 over FRAMES frames once ON is set, back to 0 at once
 * when ON clears (a modal fades in, and is simply gone when it closes). */
int motion_fade(int key, int on, int frames);

#endif
