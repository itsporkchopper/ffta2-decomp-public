#include "types.h"
typedef struct { u8 pad[0x196]; u8 b196; u8 pad1[0x1ac - 0x197]; u16 h1ac; u8 pad2[0x388 - 0x1ae]; s32 f388; } Obj;
typedef struct { u8 a; u8 pad[3]; } E;
extern Obj *Obj_FindById(s32 id);
extern E data_0211c3f0[], data_0211c3f1[], data_0211c3f2[], data_0211c3f3[];

void Obj_SetWindowFrameColorPreset(s32 id, s32 i)
{
    Obj *o = Obj_FindById(id);
    if (o->f388 != 2) return;
    o->h1ac = data_0211c3f0[i].a | (data_0211c3f1[i].a << 5) | (data_0211c3f2[i].a << 10);
    o->b196 = data_0211c3f3[i].a;
}
