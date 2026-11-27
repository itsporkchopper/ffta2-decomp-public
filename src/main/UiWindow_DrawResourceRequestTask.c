#include "types.h"

typedef struct {
    u8 p0[0x14];
    s32 f14_0 : 1;
    s32 f14_r : 31;
    u32 f18;
    u8 p1[0xc];
    u32 f28;
} I;

typedef struct {
    u8 p0[8];
    I *f8;
} O;

typedef struct {
    u8 p0[0x24];
    s32 x;
    s32 y;
    u32 pad;
} S;

extern void Map_GetViewPosition(s16 *a, s16 *b);
extern void MTX_Identity43_(S *s);
extern void MTX_Scale43_(S *s, s32 a, s32 b, s32 c);
extern void Graphics_DrawDisplayInstance(u32 a, S *s, s32 b, u32 c, s32 d, s32 e);

void UiWindow_DrawResourceRequestTask(O *o)
{
    S s;
    s16 y;
    s16 x;
    I *i = o->f8;
    if (i->f14_0) {
        return;
    }
    Map_GetViewPosition(&y, &x);
    MTX_Identity43_(&s);
    MTX_Scale43_(&s, 0x1000, 0x1000, 0x80000);
    s.x = y + 0x80;
    s.y = x + 0x60;
    Graphics_DrawDisplayInstance(i->f28, &s, 0, i->f18, 1, 0x7f800);
}
