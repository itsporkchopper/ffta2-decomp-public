#include "types.h"

typedef struct F {
    u8 p0[7];
    u8 b7;
} F;

extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern s32 Unit_FindReciprocalFlagRelationPartner(s32 a);
extern void Unit_SetFlag(s32 a, s32 b, s32 c);
extern F *SystemData_GetUnitFlagRecord(s32 a);
extern u8 *Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_GetReciprocalFlagRelationPartner(s32 a);

static inline s32 chk(s32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

s32 Unit_ClearReciprocalFlagRelation(s32 a)
{
    s32 r;
    F *f;
    if (a == 0) return 0;
    if (chk(a)) return 0;
    r = 0;
    if (Unit_TestFlag(a, 0x13) != 0) {
        r = Unit_FindReciprocalFlagRelationPartner(a);
        if (r != 0) *(u8 *)(Unit_GetProperty(r, 1) + 0x23) = 0;
        Unit_SetFlag(r, 0x14, 0);
        f = SystemData_GetUnitFlagRecord(0x14);
        if (f->b7 != 0xff) Unit_GetBattleSlotProperty(r, 0x40)[f->b7] = 0;
        Unit_SetFlag(a, 0x13, 0);
        f = SystemData_GetUnitFlagRecord(0x13);
        if (f->b7 != 0xff) Unit_GetBattleSlotProperty(a, 0x40)[f->b7] = 0;
    }
    if (Unit_TestFlag(a, 0x14) != 0) {
        s32 t = Unit_GetReciprocalFlagRelationPartner(a);
        if (t != 0) Unit_ClearReciprocalFlagRelation(t);
    }
    return r;
}
