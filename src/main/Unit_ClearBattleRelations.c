#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern s32 Unit_ClearReciprocalFlagRelation(s32 a);
extern void Unit_SetSecondBattleRelationPartner(s32 a, s32 b);
extern void Unit_SetFlag(s32 a, s32 b, s32 c);
extern void Unit_SetFirstBattleRelationPartner(s32 a, s32 b);
extern s32 BattleSlot_GetProperty(u8 *p, s32 b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Unit_GetSecondBattleRelationPartner(s32 a);
extern s32 Unit_GetFirstBattleRelationPartner(s32 a);

static inline s32 isz(s32 id)
{
    return Unit_GetProperty(id, 6) == 0;
}

static inline s32 chk(s32 id, s32 m)
{
    return (Unit_GetProperty(id, 8) & m) != 0;
}

#pragma opt_lifetimes off

s32 Unit_ClearBattleRelations(s32 a)
{
    s32 res;
    s32 i;
    s32 o;
    u8 *p;
    s32 flag;

    p = BattleSlot_GetArray();
    res = Unit_ClearReciprocalFlagRelation(a);
    Unit_SetSecondBattleRelationPartner(a, 0);
    Unit_SetFlag(a, 0x3b, 0);
    Unit_SetFirstBattleRelationPartner(a, 0);
    Unit_SetFlag(a, 0x35, 0);
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (o == 0) goto next;
    if (isz(o)) goto next;
    if (chk(o, 0x20)) goto next;
    flag = 0;
    if (chk(o, 0x20)) {
        if (chk(o, 0x1000)) flag = 1;
    }
    if (flag != 0) goto next;
    flag = Unit_GetSecondBattleRelationPartner(o);
    if (flag == a) {
        Unit_SetSecondBattleRelationPartner(o, 0);
        Unit_SetFlag(o, 0x3b, 0);
    }
    flag = Unit_GetFirstBattleRelationPartner(o);
    if (flag == a) {
        Unit_SetFirstBattleRelationPartner(o, 0);
        Unit_SetFlag(o, 0x35, 0);
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    return res;
}
