#include "types.h"

typedef struct { u8 pad[0xc0]; void *c0; } Q;

extern u8 *Battle_GetContext(void);
extern Q *UnitActor_FindByUnit(u8 *p, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 BattleSlot_GetProperty(u32 a, u32 b);
extern void UnitActor_GetBattleSlotPosition(Q *q, u8 *d, u8 *e);
extern s32 Battle_FindTileSearchDestinationAlongPath(void *c0, u32 b, u32 c, u8 *d, u8 *e, u16 n);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(Q *q, u32 a, u32 b, u16 n);

s32 Battle_FindUnitReachableDestinationTowardTile(u32 *a, u32 b, u32 c, u8 *d, u8 *e)
{
    s32 r;
    Q *q;
    s32 n;
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, *a);
    n = BattleSlot_GetProperty(Unit_GetProperty(*a, 1), 0x34);
    r = 0;
    if (q->c0 == 0) {
        UnitActor_GetBattleSlotPosition(q, d, e);
        r = 1;
        goto done;
    }
    goto cond;
body:
    r = Battle_FindTileSearchDestinationAlongPath(q->c0, b, c, d, e, n);
    if (r != 0 && Battle_IsActorTileAllowedBySearchAndObjects(q, d[0], e[0], n) != 0) {
        goto done;
    }
    n--;
cond:
    if (n >= 0) goto body;
done:
    return r;
}
