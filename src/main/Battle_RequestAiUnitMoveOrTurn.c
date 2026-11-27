#include "types.h"

typedef struct { u8 pad[0xc0]; s32 fc0; } T;
typedef struct { u8 pad[0x10]; u32 f10; u32 pad14; u8 f18; u8 f19; u8 pad2[1]; u8 f1b; } E;

extern u32 Unit_GetProperty(void *, s32);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, void *);
extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern void *Battle_GetDirectionTowardFilteredUnitOrRandom(void *);
extern void Battle_QueueAiUnitTurn(void *, void *);
extern u32 BattleSlot_GetProperty(u32, s32);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(T *, u32, u32, u32);
extern E *Battle_FindFreeActionCommand(u8 *);
extern void Battle_AppendActionCommand(u8 *, E *);

#pragma opt_lifetimes off
u32 Battle_RequestAiUnitMoveOrTurn(void **o, u32 x, u32 y)
{
    u32 a;
    u32 b;
    void *t;
    u32 id;
    E *e;
    t = *o;
    id = Unit_GetProperty(t, 1);
    t = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, t);
    a = Unit_GetBattleSlotProperty(*o, 0x2e) & 0xff;
    b = Unit_GetBattleSlotProperty(*o, 0x2f) & 0xff;
    if (a == x && b == y) {
        Battle_QueueAiUnitTurn(o, Battle_GetDirectionTowardFilteredUnitOrRandom(o));
        return 1;
    }
    if (((T *)t)->fc0 == 0) {
        id = 0;
    } else {
        id = Battle_IsActorTileAllowedBySearchAndObjects((T *)t, x, y, (u16)BattleSlot_GetProperty(id, 0x34));
        if (id != 0) {
            e = Battle_FindFreeActionCommand(Battle_GetContext());
            e->f1b |= 1;
            Battle_AppendActionCommand(Battle_GetContext(), e);
            e->f10 = 0x40000000;
            e->f18 = x;
            e->f19 = y;
        }
    }
    return id;
}
