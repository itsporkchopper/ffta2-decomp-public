#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
void EventScript_SyncActorDirectionsAndPlacements(void)
{
    u8 *p;
    u32 h;
    s32 i;
    s32 n;
    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    h = BattleSlot_GetProperty(p, 0x4a);
    if (!z6(h)) {
        n = 0;
        if (m8(h, 0x20)) {
            if (m8(h, 0x80)) n = 1;
        }
        if (!n) UnitActor_CopyDirectionAndPlacementToBattleSlot(h);
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
