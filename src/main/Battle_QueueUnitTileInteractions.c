#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u32 BattleMapObject_HasEligibleFootprintInteraction(u32 a, u32 b, u32 c, u32 d);
extern u8 *Battle_ReserveStateChangeOrTileInteractionRecord(u32 a);
extern u32 List_Append(u32 a, u8 *b);
typedef struct { u8 pad[0x14]; u32 f14; } T;
void Battle_QueueUnitTileInteractions(u8 *a, T *b, u32 c)
{
    u8 x = Unit_GetBattleSlotProperty(c, 0x2e);
    u8 y = Unit_GetBattleSlotProperty(c, 0x2f);
    u8 *e;
    if (BattleMapObject_HasEligibleFootprintInteraction((u32)(a + 0x328 + 0xc400), x, y, c) == 0) return;
    e = Battle_ReserveStateChangeOrTileInteractionRecord((u32)b);
    *(u32 *)(e + 0x10) = c;
    b->f14 = List_Append(b->f14, e);
}
