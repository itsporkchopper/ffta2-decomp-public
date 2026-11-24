#include "types.h"
typedef struct { s16 a, b, c, d; u32 f8; u32 fc; u16 h10; u16 h12; } M;
extern void LineStepper_Init(void *, s32, s32, s32, s32);
void MapView_InitTimedMove(M *m, s16 a, s16 b, s16 c, s16 d, u16 n, s32 mode)
{
    m->a = a;
    m->b = b;
    m->c = c;
    m->d = d;
    m->h12 = 0;
    m->h10 = n;
    m->f8 = 0;
    m->fc = mode;
    if (mode != 1) return;
    LineStepper_Init((u8 *)m + 0x14, a, 0, c, (s16)n);
    LineStepper_Init((u8 *)m + 0x2a, b, 0, d, (s16)n);
}
