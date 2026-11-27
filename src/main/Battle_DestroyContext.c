#include "types.h"
typedef struct { u8 *p; u8 f4; } G;
extern G gBattleControl;
extern u8 *Battle_GetContext(void);
extern void Battle_ReleaseUnitAiRuntime(void);
extern void Mem_Free(void *p);
extern void SpriteFrame_FreeRuntimeAndClear(void);
extern void Battle_ReleaseActionList(u32 a);
extern void *ScriptVm_Destroy(void);
extern void UnitActorManager_ReleaseActorsAndFrames(void *p);
extern void SpriteAnim_FreeManager(void *p);
extern void SpriteResource_FreeCache(void *p);
extern void Battle_ClearTileSearchQueueAndReleaseBuffer(void);
extern void BattleCalc_Release(void *p);
extern void Battle_ClearMapObjects(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void Battle_ClearArrowFrameAndInstances(void);
#define F(o) (*(u32 *)(gBattleControl.p + (o)))
void Battle_DestroyContext(void)
{
    Battle_ReleaseUnitAiRuntime();
    if (gBattleControl.p != 0) {
        if (F(0xc940) != 0) {
            Mem_Free((void *)*(u32 *)(Battle_GetContext() + 0xc940));
            *(u32 *)(Battle_GetContext() + 0xc940) = 0;
        }
        if (F(0xc920) != 0) {
            SpriteFrame_FreeRuntimeAndClear();
            F(0xc920) = 0;
        }
        Battle_ReleaseActionList(F(0xc91c));
        F(0xc91c) = 0;
        if (F(0xc910) != 0) {
            Mem_Free(ScriptVm_Destroy());
        }
        UnitActorManager_ReleaseActorsAndFrames(gBattleControl.p + 0x9db8);
        SpriteAnim_FreeManager(gBattleControl.p + 0x3dec);
        SpriteResource_FreeCache(gBattleControl.p);
        Battle_ClearTileSearchQueueAndReleaseBuffer();
        BattleCalc_Release(gBattleControl.p + 0xc46c);
        Battle_ClearMapObjects();
        BattleVisual_ReleaseDisplayRuntime();
        Battle_ClearArrowFrameAndInstances();
        Mem_Free(gBattleControl.p);
    }
    gBattleControl.p = 0;
    gBattleControl.f4 = 0;
}
