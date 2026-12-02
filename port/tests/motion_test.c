/* port/ui/motion.c: eased tracking driven by the frame count. */
#include <stdio.h>

#include "motion.h"

static int checks, failures;
#define CHECK(cond)                                                       \
    do {                                                                  \
        checks++;                                                         \
        if (!(cond)) {                                                    \
            failures++;                                                   \
            printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond);         \
        }                                                                 \
    } while (0)

int main(void)
{
    unsigned long long f = 100;
    /* first sight: at the target */
    motion_frame(f);
    CHECK(motion_track(1, 40, 8) == 40);
    /* a new target: moves there over 8 frames, monotonic, never past it */
    motion_frame(++f);
    int v = motion_track(1, 120, 8), last = 40;
    CHECK(v == 40);
    int monotonic = 1;
    for (int i = 1; i <= 8; i++) {
        motion_frame(++f);
        v = motion_track(1, 120, 8);
        monotonic &= v >= last && v <= 120;
        last = v;
    }
    CHECK(monotonic);
    CHECK(v == 120);
    /* ease-out: 1 - (1 - 1/4)^2 = 7/16 of the way after a quarter of the time */
    motion_frame(++f);
    motion_track(1, 200, 8);
    motion_frame(f += 2);
    v = motion_track(1, 200, 8);
    CHECK(v == 120 + 80 * 7 / 16);
    /* a key not asked for for a while starts at its target again */
    motion_frame(f += 10);
    CHECK(motion_track(1, 0, 8) == 0);
    /* reduced motion: always the target */
    motion_set_reduced(1);
    motion_frame(++f);
    CHECK(motion_track(1, 300, 8) == 300);
    motion_set_reduced(0);
    /* fades: up over the frames once on, 0 at once when off */
    motion_frame(++f);
    CHECK(motion_fade(2, 1, 6) == 0);
    motion_frame(f += 3);
    v = motion_fade(2, 1, 6);
    CHECK(v > 128 && v < 255);
    motion_frame(f += 3);
    CHECK(motion_fade(2, 1, 6) == 255);
    motion_frame(++f);
    CHECK(motion_fade(2, 0, 6) == 0);
    motion_set_reduced(1);
    motion_frame(++f);
    CHECK(motion_fade(2, 1, 6) == 255);
    motion_set_reduced(0);
    /* many keys: every one is tracked (more than the slot count recycles the oldest) */
    motion_frame(++f);
    for (int k = 100; k < 200; k++)
        motion_track(k, k, 4);
    motion_frame(++f);
    CHECK(motion_track(199, 5, 4) == 199);
    printf("motion_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
