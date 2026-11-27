#include "types.h"

extern void *Unit_GetNthWeapon(void *, s32);
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Unit_BuildUsableAbilityRows(s32, void *, void *);
extern s32 Unit_BuildUsableItemAbilityRows(s32, void *, void *);
extern s32 Battle_BuildAiAbilityEvaluationRecords(void *, s32, void *, void *, void *, s32, u16 *, s32, s32);

s32 Battle_BuildUnitAiAbilityEvaluationRecords(void *x, u8 *list, s32 max, s32 d, s32 flag, u16 *out)
{
    u8 buf[0x400];
    s32 n = 0;
    s32 h;
    void *t;
    s32 cnt;
    *out = 0;
    t = Unit_GetNthWeapon(x, 0);
    h = 0;
    if (flag != 0) {
        h = (u16)Unit_GetBattleSlotProperty(x, 0x34);
    }
    cnt = Unit_BuildUsableAbilityRows(0x80, buf, x);
    n += Battle_BuildAiAbilityEvaluationRecords(list, max, x, t, buf, cnt, out, d, h);
    if (*out & 0x80) {
        cnt = Unit_BuildUsableItemAbilityRows(0x80, buf, x);
        n += Battle_BuildAiAbilityEvaluationRecords(list + n * 0x1c, max - n, x, t, buf, cnt, out, d, h);
    }
    return n;
}
