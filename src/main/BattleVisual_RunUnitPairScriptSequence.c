#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u32 f0, f4, f8; } S12;
typedef struct { u32 f0, f4; u8 pad[0x108]; u32 f110; u8 pad2[0x104]; } W;
typedef struct { u8 pad[8]; S12 *f8; } Task;
extern void MapCursor_SetMode(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(T *);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, T *);
extern void UnitActorManager_SetPaletteUpdatesWithRefresh(void *, u32);
extern u32 BattleVisual_RequestUnitPairEffectResourceMode2(void);
extern u32 BattleVisual_RequestUnitPairEffectResourceMode3(void);
extern void BattleVisual_CreateUnitPairEffectInstanceModeTwo(u32, u32);
extern void BattleVisual_CreateUnitPairEffectInstanceModeThree(u32, u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, T *);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Dir_FromDelta(s32, s32);
extern s32 Unit_GetDirection(u32);
extern u32 File_ReadAllocated(const void *, u32 *, T *, u32);
extern u32 ScriptVm_GetContextSizeForProgram(u32, u32);
extern u8 *Mem_AllocHeap5(u32);
extern void ScriptVm_BindProgram(void *, u32, u32, void *);
extern Task *Task_Create(u32, void *, u32, u32);
extern void BattleScript_RunActionProgramTask(void);
extern void BattleScript_DispatchNative(void);
extern void ScriptVm_PrepareEntryCall(void *, const void *, u32, u32, s32);
extern void Task_Pause(T *);
extern u32 Unit_GetProperty(u32, u32);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern void Efx_WaitForHandleFinishedOrAbsent(u32, T *);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void UnitActor_Release(void *, u32);
extern void Battle_BuildUnitOrder(void *, u32, u32, u32, u32 *, u32, u32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_StartUnitStripUnitListTransition(u32 *, u32, u32);
extern void Unit_RemoveFromBattle(u32);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern void BattleVisual_EndPresentationContext(u8 *, T *, u32, u32, u32);
extern const u8 gBattleCrideOffScriptPath[];
extern const u8 gBattleCrideScriptPath[];
extern const u8 gBattleVisualUnitPairScriptEntryArgumentFormat[];
void BattleVisual_RunUnitPairScriptSequence(u8 *self, T *r9, u32 r8, u32 d, u32 e)
{
    u32 (*fa)(void) = e ? BattleVisual_RequestUnitPairEffectResourceMode2 : BattleVisual_RequestUnitPairEffectResourceMode3;
    void (*fb)(u32, u32) = e ? BattleVisual_CreateUnitPairEffectInstanceModeTwo : BattleVisual_CreateUnitPairEffectInstanceModeThree;
    u8 bf, be, bd, bc;
    u32 sz;
    S12 st;
    W w;
    u32 h;
    s32 ang;
    u32 r7;
    u8 *buf;
    Task *task;
    s32 one;
    MapCursor_SetMode(0);
    MI_CpuFill8(&st, 0, 0xc);
    MI_CpuFill8(&w, 0, 0x218);
    Battle_RequestFirstCachedOrderUnitPreviewAndWait(r9);
    BattleVisual_BeginPresentationContext(self, 0, r9);
    UnitActorManager_SetPaletteUpdatesWithRefresh(self + 0x1b8 + 0x9c00, 1);
    h = fa();
    w.f110 = h;
    Efx_WaitForHandleReadyOrAbsent(h, r9);
    Unit_GetTilePosition(r8, &bf, &be);
    if (d != 0) {
        Unit_GetTilePosition(d, &bd, &bc);
        ang = Dir_FromDelta((s8)(bd - bf), (s8)(bc - be));
    } else {
        ang = Unit_GetDirection(r8);
    }
    if (e != 0) {
        r7 = File_ReadAllocated(gBattleCrideOffScriptPath, &sz, r9, 1);
    } else {
        r7 = File_ReadAllocated(gBattleCrideScriptPath, &sz, r9, 1);
    }
    sz = ScriptVm_GetContextSizeForProgram(r7, 0x800);
    buf = Mem_AllocHeap5(sz);
    MI_CpuFill8(buf, 0, sz);
    ScriptVm_BindProgram(buf, r7, 0x800, BattleScript_DispatchNative);
    task = Task_Create(5, BattleScript_RunActionProgramTask, 0x1000, 0xa9);
    task->f8 = &st;
    st.f4 = (u32)&w;
    w.f0 = (u32)task;
    w.f4 = (u32)r9;
    st.f0 = (u32)buf;
    ScriptVm_PrepareEntryCall(buf, gBattleVisualUnitPairScriptEntryArgumentFormat, r8, d, ang);
    Task_Pause(r9);
    r9->f0c(1);
    fb(h, (u8)Unit_GetProperty(d ? d : r8, 2));
    one = 1;
    goto c1;
b1:
    r9->f0c(one);
c1:
    if (((volatile S12 *)&st)->f8 == 0) goto b1;
    goto c2;
b2:
    r9->f0c(one);
c2:
    {
        u8 *t = Battle_GetContext();
        s32 v;
        if (t == 0) v = one;
        else v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (v == 0) goto b2;
    }
    r9->f0c(1);
    Efx_WaitForHandleFinishedOrAbsent(h, r9);
    goto c3;
b3:
    r9->f0c(one);
c3:
    if (*(u32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0) goto b3;
    if (d != 0) {
        UnitActor_Release(self + 0x1b8 + 0x9c00, UnitActor_FindByUnit(self + 0x1b8 + 0x9c00, d));
        Battle_BuildUnitOrder(self + 0x380 + 0xc000, 0, 0x18, 0, &d, 1, *(u16 *)(self + 0xc400 + 0x66));
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_StartUnitStripUnitListTransition(&d, 1, 1);
            do {
                r9->f0c(1);
            } while (MenuGraphics_GetUnitStripState() != 1);
        }
        Unit_RemoveFromBattle(d);
        MenuGraphics_ClearEligibleUnitStripExitMarks();
    }
    UnitActor_CopyDirectionAndPlacementToBattleSlot(r8);
    BattleVisual_EndPresentationContext(self, r9, 0, 0, 0);
}
