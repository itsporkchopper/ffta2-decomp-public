#include "types.h"
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 UnitActor_GetUnit(void *n);
void *UnitActorManager_FindActorCoveringTile(u8 *o, u32 x, u32 y)
{
    void **n = *(void ***)(o + 0x25a0);
    goto cond;
body:
    {
        u32 a = (u8)(*(s16 *)((u8 *)n + 0x30) / 32);
        u32 b = (u8)(*(s16 *)((u8 *)n + 0x34) / 32);
        if (a == x && b == y) return n;
        if (Unit_FootprintContainsTile(UnitActor_GetUnit(n), a, b, x, y)) return n;
    }
    n = (void **)*n;
cond:
    if (n != 0) goto body;
    return 0;
}
