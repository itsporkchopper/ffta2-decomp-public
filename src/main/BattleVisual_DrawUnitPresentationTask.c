#include "types.h"
typedef struct { u8 pad[0x24]; s32 f24, f28, f2c; } B;
typedef struct { void *f0; u32 f4, f8, fc, f10; u32 f14; } O;
typedef struct { u8 pad[8]; O *f8; } Tk;
extern void Map_GetViewPosition(s16 *, s16 *);
extern void MTX_Identity43_(B *);
extern void MTX_Scale43_(B *, s32, s32, s32);
extern void Graphics_DrawDisplayInstance(void *, B *, u32, u32, u32, u32);
void BattleVisual_DrawUnitPresentationTask(Tk *t)
{
    O *o = t->f8;
    s16 y, x;
    B b;
    Map_GetViewPosition(&y, &x);
    MTX_Identity43_(&b);
    MTX_Scale43_(&b, 0x1000, 0x1000, 0x80000);
    b.f24 = y + 0x80;
    b.f28 = x + 0x60;
    Graphics_DrawDisplayInstance(o->f0, &b, 0, o->f14, 1, 0x7f800);
}
