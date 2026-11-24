#include "types.h"
typedef struct { s16 a, b, c, d; u32 f8; u32 fc; u16 h10; u16 h12; } M;
extern void LineStepper_Init(void *, s32, s32, s32, s32);
extern s32 FX_Sqrt(s32);
void MapView_InitMoveBySpeed(M *m, s16 a, s16 b, s16 c, s16 d, u16 n, s32 mode)
{
    s32 dy = (d - b) * 2;
    s32 dx = (c - a) * 2;
    s32 r;
    m->a = a;
    m->b = b;
    m->c = c;
    m->d = d;
    m->h12 = 0;
    r = FX_Sqrt((dx * dx + dy * dy) << 12);
    m->h10 = (u16)(n - 1 + r / 4096) / n;
    if (m->h10 == 0) m->h10 = 1;
    m->f8 = 1;
    m->fc = mode;
    if (mode != 1) return;
    LineStepper_Init((u8 *)m + 0x14, a, 0, c, (s16)m->h10);
    LineStepper_Init((u8 *)m + 0x2a, b, 0, *(volatile s16 *)&d, (s16)m->h10);
}
