#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_TestFlagSafe();
extern void Unit_RemoveFromBattleWithActor();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
void EventScript_RemoveBattleUnitsByMode(u32 a)
{
    u8 *p;
    u32 h;
    s32 i;
    s32 fl;
    s32 y;
    s32 x;
    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    h = BattleSlot_GetProperty(p, 0x4a);
    if (!z6(h)) {
        if (Unit_TestFlagSafe(h, 1) == 0) {
            fl = 0;
            switch (a) {
            case 1:
                if (m8(h, 1)) fl = 1;
                break;
            case 2:
                if (m8(h, 4)) fl = 1;
                break;
            case 4:
                if (m8(h, 0x20)) fl = 1;
                break;
            case 0:
                y = 0;
                x = 0;
                if (!m8(h, 1)) {
                    if (!m8(h, 4)) x = 1;
                }
                if (x) {
                    if (!m8(h, 0x20)) y = 1;
                }
                if (y) fl = 1;
                break;
            }
            if (fl) Unit_RemoveFromBattleWithActor(h);
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
