/* Scenes driven by data and time. A template is a kit scene (kit_scene.h)
 * with values filled in just before it is drawn, so one file serves every
 * state of a screen and every frame of its motion:
 *
 *   $name  ${name}   the variable's text (the host's KitVar list)
 *   ${name|text}     the same, or TEXT when the host gave no such variable
 *   $(expr)          a whole-number expression
 *   $$               a literal $
 *
 * Built-in variables: tick (the draw's tick), width (640), height (360).
 * A variable given by the host hides a built-in of the same name.
 *
 * Expressions: numbers (decimal or 0x hex), variables whose text is a
 * number, + - * / %, unary -, comparisons (< <= > >= == !=, giving 1 or
 * 0), parentheses, and
 *
 *   min(a,b) max(a,b) abs(a) clamp(v,lo,hi) if(c,a,b)
 *   lerp(a,b,t,d)    from a to b as t goes 0..d, held outside
 *   ease(a,b,t,d)    the same, slowing into b
 *   back(a,b,t,d)    the same, overshooting b a little before settling
 *   ping(t,period,n) 0..n..0 over each period (a bob or pulse)
 *   loop(t,period)   t % period, never negative
 *   step(t,n)        t / n, rounded down
 *   wave(t,period,n) n x a sine wave, -n..n over each period
 *   hop(t,period,n)  n x an arch, 0..n..0 over each period (a jump)
 *   rand(seed,n)     0..n-1, the same for the same seed
 *   shake(t,d,n)     within +-n, dying away as t goes 0..d, then 0
 *
 *   frame $(ease(-220, 8, tick, 16)) 40 220 120 title=2
 *   text 16 60 200 16 "$name" ink=$(if(hp < 10, 1, 0))
 *
 * Division by zero, a missing variable, a variable that is not a number
 * in an expression, or bad syntax is an error: the place expands to
 * nothing (0 for an expression) and is counted. */
#ifndef PORT_KIT_TEMPLATE_H
#define PORT_KIT_TEMPLATE_H

#include "kit_draw.h"

typedef struct {
    const char *name;
    const char *value;
} KitVar;

/* EXPR's value in *OUT; 0 on success. */
int kit_template_eval(const char *expr, const KitVar *vars, int count, unsigned int tick, long long *out);
/* SOURCE expanded, to free(); *ERRORS (may be NULL) is the number of
 * places that failed. NULL without memory or SOURCE. */
char *kit_template_expand(const char *source, const KitVar *vars, int count, unsigned int tick, int *errors);
/* Expand and draw. Returns failed scene lines plus failed expansions (the
 * first message in ERROR), -1 without memory. */
int kit_template_draw(Canvas *c, UiRect clip, const char *source, const KitVar *vars, int count, unsigned int tick,
                      char *error, int error_size);
/* The same from a file; -1 when it cannot be read. */
int kit_template_draw_file(Canvas *c, UiRect clip, const char *path, const KitVar *vars, int count, unsigned int tick,
                           char *error, int error_size);

#endif
