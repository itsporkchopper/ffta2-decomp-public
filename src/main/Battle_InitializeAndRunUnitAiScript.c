#include "types.h"
typedef struct { u8 p[6]; s16 cnt; } H;
typedef struct { u32 f0; u8 p4[6]; u16 ha; u8 pc[0xc]; u32 f18; u32 f1c; u8 *f20; u8 p24[0x54]; u8 f78[4]; u16 h7c; u8 p7e[0x10f8a]; u32 f11008; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern u8 gBattleUnitAiScriptEntryArgumentFormat[];
extern void Battle_DispatchUnitAiGameDataNative();
extern void Battle_DispatchAiVmNative();
extern void Battle_AccumulateAiUnitInfluenceGrid(G *g, u32 a);
extern H *Battle_GetCurrentAiAbilityList(G *g);
extern s32 Battle_BuildUnitAiAbilityEvaluationRecords(u32 a, void *b, s32 c, s32 d, s32 e, void *f);
extern s32 Battle_RandomizeAndSortAiAbilityRecordsForLimit(void *a, s32 b, s32 c);
extern void Battle_MarkDistantRedundantAiAbilities(G *g);
extern void Battle_MarkExcessAiAbilityCandidates(G *g);
extern s32 Unit_GetProperty(u32 a, s32 b);
extern u8 *Battle_GetContext(void);
extern void MI_CpuFill8(u8 *a, s32 b, s32 c);
extern void ScriptVm_BindProgram(u8 *a, u32 b, s32 c, void *d);
extern void ScriptVm_PrepareEntryCall(u8 *a, void *b, u32 c, u32 d);
extern void ScriptVm_ResumeAfterDelay(u8 *a);
void Battle_InitializeAndRunUnitAiScript(void)
{
    G *g = gBattleCurrentUnitAiRuntime;
    H *h;
    s32 fl;
    g->ha |= 1;
    Battle_AccumulateAiUnitInfluenceGrid(g, 0);
    fl = (g->f11008 & 2) != 0;
    h = Battle_GetCurrentAiAbilityList(g);
    h->cnt = Battle_BuildUnitAiAbilityEvaluationRecords(g->f0, (u8 *)Battle_GetCurrentAiAbilityList(g) + 8, 0x20, 0, fl, g->f78);
    Battle_GetCurrentAiAbilityList(g)->cnt = Battle_RandomizeAndSortAiAbilityRecordsForLimit((u8 *)Battle_GetCurrentAiAbilityList(g) + 8, Battle_GetCurrentAiAbilityList(g)->cnt, Battle_GetCurrentAiAbilityList(g)->cnt);
    Battle_MarkDistantRedundantAiAbilities(g);
    Battle_MarkExcessAiAbilityCandidates(g);
    g->h7c = Unit_GetProperty(g->f0, 0x1f);
    *(void **)(*(u8 **)(Battle_GetContext() + 0xc494) + 0x21c) = Battle_DispatchUnitAiGameDataNative;
    MI_CpuFill8(g->f20, 0, 0x2dc);
    ScriptVm_BindProgram(g->f20, g->f18, 0x1000, Battle_DispatchAiVmNative);
    ScriptVm_PrepareEntryCall(g->f20, gBattleUnitAiScriptEntryArgumentFormat, g->f0, g->f11008);
    g->f20[0x2d8] = 1;
    ScriptVm_ResumeAfterDelay(g->f20);
}
