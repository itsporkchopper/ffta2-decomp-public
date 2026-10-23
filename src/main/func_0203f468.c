#include "types.h"

extern void func_02009594(void *p, s32 v, s32 n);

typedef struct {
    u8 p0[0x10]; u32 f10; u8 p1[0x0c]; s16 f20, f22, f24; u8 p2[0x0a];
    s32 f30, f34; u8 p3[6]; u8 f3e; u8 p4; u8 p5[4]; u16 f44;
} S;

void func_0203f468(S *s)
{
    func_02009594(s, 0, 0x54);
    s->f10 |= 1;
    s->f30 = 0x1000;
    s->f34 = 0x1000;
    s->f3e = 0x1f;
    s->f44 = 0x7fff;
    s->f20 = -0x1000;
    s->f22 = -0x1000;
    s->f24 = -0x1000;
}
