#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0xc]; u32 f91c; } G;
typedef struct {
    u8 a;
    u8 b;
    u16 pad : 9;
    u16 fl : 1;
    u16 pad2 : 6;
    u8 pad3[8];
    u32 c;
    u32 d;
    u8 pad4[0x38 - 0x14];
} T;
extern const char gScriptBuiltinResolveAndPresentUnitActionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void MI_CpuFill8(void *, u32, u32);
extern G *Battle_GetContext(void);
extern u8 *Unit_GetProperty(s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern u8 Dir_FromDelta(s8, s8);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern void BattleCalc_Release(void *);
extern u32 Battle_CreateActionList(void);
extern void Battle_ResolveActionSequence(u32, void *, void *, s32, s32, s32, s32, s32);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern void Battle_ReleaseCurrentActionList(void);
s32 ScriptBuiltin_ResolveAndPresentUnitAction(void *vm, u32 functionId)
{
    T t;
    s32 v24;
    s32 v20;
    s32 v1c;
    s32 v18;
    s32 v14;
    s32 v10;
    u8 *h;
    s32 x, y;
    MI_CpuFill8(&t, 0, 0x38);
    ScriptVm_ReadArguments(vm, gScriptBuiltinResolveAndPresentUnitActionArgumentFormat, &v24, &v18, &v14, &v20, &v1c, &v10);
    t.a = v18;
    t.b = v14;
    t.c = v1c;
    t.d = v20;
    t.fl = (u16)v10;
    h = Unit_GetProperty(v24, 1);
    x = v18 - Unit_GetBattleSlotProperty(v24, 0x2e);
    y = v14 - Unit_GetBattleSlotProperty(v24, 0x2f);
    h[0xa] = Dir_FromDelta((s8)x, (s8)y);
    BattleCalc_AcquireRuntime((u8 *)Battle_GetContext() + 0xc46c);
    for (;;) {
        if (BattleCalc_IsRuntimeReady((u8 *)Battle_GetContext() + 0xc46c) != 0) break;
        Battle_GetContext()->vt->f(1);
    }
    {
        G *g = Battle_GetContext();
        g->f91c = Battle_CreateActionList();
    }
    {
        G *g1 = Battle_GetContext();
        G *g2 = Battle_GetContext();
        u32 p = Unit_GetBattleSlotProperty(v24, 0x2e);
        u32 q = Unit_GetBattleSlotProperty(v24, 0x2f);
        Battle_ResolveActionSequence(g1->f91c, g2, &t, 1, v24, (u8)p, (u8)q, 1);
    }
    BattleCalc_Release((u8 *)Battle_GetContext() + 0xc46c);
    {
        G *g1 = Battle_GetContext();
        G *g2 = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(g1, g2->f91c, 0, 0);
    }
    Battle_ReleaseCurrentActionList();
    return 2;
}
