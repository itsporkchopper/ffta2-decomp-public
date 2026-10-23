#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct {
    u8 pad0[0x200]; s16 pos; u8 pad1[0x12]; s16 save;
    u8 pad2[0xb4]; s32 *f2cc;
} S;

extern s32 _d2f(double);
void func_0203a838(S *o, const char *fmt, char **ap) {
    s32 buf[32];
    s32 n, i, k;
    if (fmt == 0) return;
    o->save = o->pos;
    n = 0;
    i = 0;
    for (;;) {
        s32 c = fmt[i];
        if (c == 0) break;
        if (c == '%') {
            i++;
            c = fmt[i];
            if (c == 'd') {
                s32 v = *(s32 *)((*ap += 4) - 4);
                buf[n++] = v;
            } else if (c == 'f') {
                double d = *(double *)((*ap += 8) - 8);
                buf[n++] = _d2f(d);
            }
        }
        i++;
    }
    k = 0;
    goto cond;
body:
    {s32 j = o->pos + n - k; j -= 1; o->f2cc[j] = buf[k];}
    k++;
cond:
    if (k < n) goto body;
    o->pos += (s16)n;
    o->f2cc[o->pos++] = 0;
}
