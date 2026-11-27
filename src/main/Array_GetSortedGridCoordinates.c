#include "types.h"
typedef struct { u8 p[8]; u8 d; } O;
extern u8 *Battle_GetAiTargetTileIndexList(void);
u32 Array_GetSortedGridCoordinates(O *o, s32 i, u8 *r, u8 *q)
{
    u8 *t = Battle_GetAiTargetTileIndexList();
    s32 v;
    if (i >= *(u16 *)(t + 0x800)) return 0;
    v = ((u16 *)t)[i];
    *q = v / o->d;
    *r = v % o->d;
    return 1;
}
