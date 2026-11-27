#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSortOrReplaceUnitListArgumentFormat[];
extern void MI_CpuFill8(void *, s32, u32);
extern void BattleScript_GetUnitListMeanProjectedPosition(u32 *, s32, s32 *, s32 *);
extern void MATH_QSort(u32 *, s32, s32, void *, s32);
extern s32 BattleScript_CollectUnitsExcludingFlagOne(u32 *, s32);
extern s32 BattleScript_CompareUnitsAroundCenter();
extern u16 gBattleScriptSortCenterX;
extern u16 gBattleScriptSortCenterY;
typedef struct S { u8 pad0[0x208]; s32 f208; u8 pad1[0xc4]; u8 *f2d0; } S;
typedef struct T { u8 pad[0x114]; u16 h114; u8 pad2[0xe]; u32 *f124; } T;
s32 BattleScriptNative_SortOrReplaceUnitList(S *s)
{
    T *t;
    u32 buf[12];
    s32 mode, x, y;
    t = (T *)s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptNativeSortOrReplaceUnitListArgumentFormat, &mode);
    MI_CpuFill8(buf, 0, 0x30);
    switch (mode) {
    case 0:
        BattleScript_GetUnitListMeanProjectedPosition(t->f124, t->h114, &x, &y);
        gBattleScriptSortCenterX = x;
        gBattleScriptSortCenterY = y;
        MATH_QSort(t->f124, t->h114, 4, BattleScript_CompareUnitsAroundCenter, 0);
        s->f208 = t->h114;
        break;
    case 1: {
        s32 n = BattleScript_CollectUnitsExcludingFlagOne(buf, 12);
        s32 i = 0;
        goto c;
    b:
        t->f124[i] = buf[i];
        i++;
    c:
        if (i < n) goto b;
        s->f208 = n;
        break;
    }
    }
    return 2;
}
