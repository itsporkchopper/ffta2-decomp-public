#include "types.h"
typedef struct {
    u8 pad0[0xc910];
    u32 f910;
    u32 f914;
    u32 pad918[2];
    u32 f920;
    u32 f924;
    u32 pad928[2];
    u32 f930;
    u8 pad934[2];
    u8 f936;
} G;
extern G *Battle_GetContext(void);
extern s32 Battle_GetCameraMoveState(void);
extern s32 CameraCurve_Update(void *p);
extern void Battle_ApplyPendingUnitWindowSelections(void);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
extern void Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, s32 e);
extern s32 UiWindow_GetFixedPointValueState(void);
extern void UiWindow_ShowFixedPointValue(s32 v);
extern void UiWindow_SetFixedPointValue(s32 v);
extern void UnitActorManager_StepPendingMovements(void *p);
extern void MapCursor_UpdatePositionSnapshot(void);
extern void BattleVisual_UpdateDirectionCursorBlink(u32 v);
extern void SpriteResource_PurgeUnusedGraphics(void *p);
extern void SpriteResource_UpdateLoads(void *p);
extern void UnitActorManager_ProcessCommandQueues(void *p);
extern void ScriptVm_PushArguments(u32 a, const void *b, ...);
extern s32 ScriptVm_CallFunction(u32 a, s32 b, s32 c);
extern s32 Battle_UpdateUnitSelectionFromInput(void *p, s32 a, s32 b, u32 c, s32 d);
extern void UnitActorManager_UpdateActorVisualStates(void *p);
extern void BattleVisual_UpdateActiveDisplaysAndIndicatorQueues(u32 v);
extern void SpriteAnim_UpdateAll(void *p);
extern void UnitActorManager_StepFrameSequences(void *p);
extern const u8 gBattleRuntimeCurrentUnitQueryArgumentFormat[], gBattleRuntimeFallbackUnitQueryArgumentFormat[], gBattleRuntimeUnitSelectionChangeArgumentFormat[];

#define F(off) (*(s16 *)((u8 *)Battle_GetContext() + (off)))
#define U32(off) (*(u32 *)((u8 *)Battle_GetContext() + (off)))
#define PTR(off) ((void *)((u8 *)Battle_GetContext() + (off)))

void Battle_UpdateRuntimeTask(void)
{
    s16 x8, x6, x4;
    s32 e, r4, r6, r5, r7;
    if (Battle_GetContext() == 0) return;
    if (Battle_GetCameraMoveState() != 0) {
        if (CameraCurve_Update(PTR(0xc594)) != 0) Battle_GetContext()->f936 = 0;
    }
    Battle_ApplyPendingUnitWindowSelections();
    if (Battle_GetContext()->f930 & 2) {
        if (MapCursor_GetMode() != 0) {
            MapCursor_GetTilePosition(&x8, &x6, &x4);
            Map_GetTileSurfaceWorldPosition(&x8, &x6, &x4, x8 & 0xff, x4 & 0xff);
            F(0xc938) = x6;
        }
        e = UiWindow_GetFixedPointValueState();
        if (e == 0 || e == 6) {
            UiWindow_ShowFixedPointValue(F(0xc938));
        } else {
            G *g = Battle_GetContext();
            if (*(s16 *)((u8 *)g + 0xc93a) != F(0xc938)) UiWindow_SetFixedPointValue(F(0xc938));
        }
        {
            G *g = Battle_GetContext();
            *(s16 *)((u8 *)g + 0xc93a) = F(0xc938);
        }
    }
    if (*((u8 *)Battle_GetContext() + 0xc464) == 1) UnitActorManager_StepPendingMovements(PTR(0x9db8));
    MapCursor_UpdatePositionSnapshot();
    if (U32(0xc920) != 0) BattleVisual_UpdateDirectionCursorBlink(U32(0xc920));
    SpriteResource_PurgeUnusedGraphics(Battle_GetContext());
    SpriteResource_UpdateLoads(Battle_GetContext());
    UnitActorManager_ProcessCommandQueues(PTR(0x9db8));
    if (Battle_GetContext()->f930 & 1) {
        ScriptVm_PushArguments(Battle_GetContext()->f910, gBattleRuntimeCurrentUnitQueryArgumentFormat);
        r4 = ScriptVm_CallFunction(Battle_GetContext()->f910, 4, 1);
        ScriptVm_PushArguments(Battle_GetContext()->f910, gBattleRuntimeFallbackUnitQueryArgumentFormat);
        r6 = ScriptVm_CallFunction(Battle_GetContext()->f910, 6, 1);
        r7 = (Battle_GetContext()->f930 & 0x10) ? 1 : 0;
        {
            G *g = Battle_GetContext();
            r5 = Battle_UpdateUnitSelectionFromInput((u8 *)g + 0x9db8, r4, r6, Battle_GetContext()->f914, r7);
        }
        {
            G *g = Battle_GetContext();
            g->f930 &= ~0x10;
        }
        if (r5 != r4) {
            ScriptVm_PushArguments(Battle_GetContext()->f910, gBattleRuntimeUnitSelectionChangeArgumentFormat, r5);
            ScriptVm_CallFunction(Battle_GetContext()->f910, 5, 1);
        }
    }
    UnitActorManager_UpdateActorVisualStates(PTR(0x9db8));
    if (U32(0xc924) != 0) BattleVisual_UpdateActiveDisplaysAndIndicatorQueues(U32(0xc924));
    SpriteAnim_UpdateAll(PTR(0x3dec));
    UnitActorManager_StepFrameSequences(PTR(0xc3e0));
}
