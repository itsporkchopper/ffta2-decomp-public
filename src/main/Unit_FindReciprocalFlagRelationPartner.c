#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 k);
extern s32 Unit_TestFlag(u32 unit, s32 k);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}

u32 Unit_FindReciprocalFlagRelationPartner(u32 o)
{
    s32 i;
    u32 key;
    u32 r;
    u32 e;
    u32 t;
    r = 0;
    key = (u8)Unit_GetProperty(o, 2);
    i = r;
    goto cond;
body:
    if (Battle_GetUnitTable()[i] != 0) {
        e = Battle_GetUnitTable()[i];
        if (!has(e, 0x20)) {
            if (Unit_TestFlag(e, 0x14) != 0) {
                t = Unit_GetBattleSlotProperty(e, 0x44);
                if ((u8)t == key) r = e;
            }
        }
    }
    i++;
cond:
    if (i < 0x12) goto body;
    return r;
}
