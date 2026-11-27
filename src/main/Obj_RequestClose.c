#include "types.h"
typedef struct { u8 p[0xc]; s32 fc; u8 q[0x18c]; s32 f19c; s32 f1a0; u8 r[0xcc]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; } O;
extern void Sound_PlayMenuEffect(int);
extern void HitRects_Unregister(s32);
void Obj_RequestClose(O *o)
{
    if (o->f1a0 == 3) return;
    o->f1a0 = 3;
    if (o->fc != 2 && o->b6 == 0) Sound_PlayMenuEffect(5);
    if (o->f19c == 0) return;
    HitRects_Unregister(o->f19c);
    o->f19c = 0;
}
