#include "types.h"
extern BOOL func_0205cac4(void *o);
extern s32 func_0205cc84(void *o, s32 x, s32 y);
extern void *Battle_FindUnitCoveringTile(u32 x, u32 y, s32 c);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 k);
extern s32 func_020429d8(s16 a, s16 b, s16 c, s16 d, u32 e);
extern s32 func_02042924(s16 a, s16 b, u32 c);

BOOL func_0205cb4c(void *o, s32 x0, s32 y0, s32 x1, s32 y1)
{
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    u32 v;
    if (func_0205cac4(o)) return 0;
    if (x1 < 0 || y1 < 0) return 0;
    if (func_0205cc84(o, x1, y1) == 0) return 0;
    {
        void *p = Battle_FindUnitCoveringTile((u8)x1, (u8)y1, 0);
        if (p != 0 && p != o) return 0;
    }
    ax = x0 * 32 + 0x10;
    ay = y0 * 32 + 0x10;
    bx = x1 * 32 + 0x10;
    by = y1 * 32 + 0x10;
    v = Unit_GetBattleSlotProperty(o, 0x45);
    if (func_020429d8(ax, ay, bx, by, v) == 1) return 1;
    return func_02042924(ax, ay, v) >= func_02042924(bx, by, v);
}
