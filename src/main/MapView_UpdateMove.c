#include "types.h"
typedef struct { s16 a, b, c, d; u32 f8; u32 fc; u16 h10; u16 h12; } M;
extern s16 data_02114774[];
extern s32 _s32_div_f(s32, s32);
extern void LineStepper_Step(void *);
BOOL MapView_UpdateMove(M *m, s16 *ox, s16 *oy)
{
    s32 t, dx, dy, x, px, py;
    if (m->h10 == 0) return 1;
    if (m->h12 == m->h10) {
        *ox = m->c;
        *oy = m->d;
        return 1;
    }
    m->h12 = m->h12 + 1;
    if (m->fc == 0) {
        x = m->a;
        dx = m->c - x;
        dy = m->d - m->b;
        t = (u16)_s32_div_f(m->h12 << 14, m->h10);
        t = data_02114774[(t >> 4) * 2];
        px = dx * t;
        py = dy * t;
        *ox = x + (px / 4096);
        *oy = (py / 4096) + m->b;
    } else {
        LineStepper_Step((u8 *)m + 0x14);
        LineStepper_Step((u8 *)m + 0x2a);
        *ox = *(s16 *)((u8 *)m + 0x14);
        *oy = *(s16 *)((u8 *)m + 0x2a);
    }
    if (m->h12 != m->h10) return 0;
    m->h10 = 0;
    *ox = m->c;
    *oy = m->d;
    return 1;
}
