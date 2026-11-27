#include "types.h"

typedef struct { u32 p0 : 16; u32 f16 : 2; u32 p18 : 1; u32 f19 : 1; u32 f20 : 1; } F;

extern void Map_SetQuadGroupVisible(s32);
extern F *Map_GetSavedAnimationStateByIndex(s32);

void Map_SetQuadGroupVisibleAndSaveState(s32 a, s32 b)
{
    F *p;
    Map_SetQuadGroupVisible(a);
    p = Map_GetSavedAnimationStateByIndex(a);
    p->f19 = (b != 0);
    p->f16 = 2;
    p->f20 = 1;
}
