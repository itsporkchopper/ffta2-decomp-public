#include "types.h"
typedef struct { u32 battleContext; u8 flags; u8 pad[3]; u32 f8; u32 fc; } G;
extern G gBattleControl;
typedef struct { u8 pad[0xc]; void (*yield)(s32); } M;
extern void *Mem_AllocHeap6(u32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void FileLoadQueue_Init(void *a, void *b, s32 c);
extern void Battle_ResetUnitWindowState(void);
extern void MapCursor_UpdatePositionSnapshot(void);
extern void FileLoadQueue_Enqueue(void *a, void *b, void *c, void *d, s32 e, s32 f);
extern void SpriteResource_InitCache(void *a, void *b, void *c, void *d);
extern void SpriteAnim_InitManager(void *a, void *b);
extern void UnitActorManager_Init(void *a, void *b);
extern void BattleMapObject_ClearManagerState(void *a, void *b);
extern void EfxAux_SetPlaybackBuffersSuspended(s32 a);
extern void FileLoadQueue_Wait(void *a, void *b);
extern u8 gBattleAtProcessPath[], gBattleNaUnitAnimTablePath[], gBattleNaSplashPath[], gBattleNaShadowPath[], gBattleNaXLShadowPath[];
extern void Battle_OnAtProcessLoaded(void), Battle_OnAnimationTableLoaded(void), Battle_OnSplashLoaded(void), Battle_OnShadowLoaded(void), Battle_OnXLShadowLoaded(void);
extern void Mem_TryAllocHeap6(void), Mem_AllocHeap5(void), Mem_AllocHeap5Tail(void);
void Battle_CreateContext(M *task)
{
    struct { u8 st[12]; u8 buf[0x140]; } loadQueueStorage;
    u8 *battleContext;
    u8 controlFlags;
    gBattleControl.battleContext = 0;
    MI_CpuFill8(loadQueueStorage.buf, 0, 0x140);
    FileLoadQueue_Init(loadQueueStorage.st, loadQueueStorage.buf, 8);
    gBattleControl.f8 = 0;
    Battle_ResetUnitWindowState();
    MapCursor_UpdatePositionSnapshot();
    MapCursor_UpdatePositionSnapshot();
    battleContext = Mem_AllocHeap6(0xc950);
    MI_CpuFill8(battleContext, 0, 0xc950);
    *(u32 *)(battleContext + 0xc944) = *(u32 *)0x027ffc3c;
    *(u32 *)(battleContext + 0xc948) = 0x5d588b65;
    *(u32 *)(battleContext + 0xc94c) = 0x269ec3;
    FileLoadQueue_Enqueue(loadQueueStorage.st, gBattleAtProcessPath, Battle_OnAtProcessLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.st, gBattleNaUnitAnimTablePath, Battle_OnAnimationTableLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.st, gBattleNaSplashPath, Battle_OnSplashLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.st, gBattleNaShadowPath, Battle_OnShadowLoaded, battleContext, 0xa9, 0x1000);
    SpriteResource_InitCache(battleContext, Mem_TryAllocHeap6, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager(battleContext + 0x3dec, battleContext);
    UnitActorManager_Init(battleContext + 0x9db8, battleContext + 0x3dec);
    for (;;) {
        controlFlags = gBattleControl.flags;
        if (controlFlags & 1) break;
        task->yield(1);
    }
    if (controlFlags & 2) {
        FileLoadQueue_Enqueue(loadQueueStorage.st, gBattleNaXLShadowPath, Battle_OnXLShadowLoaded, battleContext, 0xa9, 0x1000);
    }
    BattleMapObject_ClearManagerState(battleContext + 0xc728, task);
    EfxAux_SetPlaybackBuffersSuspended(0);
    FileLoadQueue_Wait(loadQueueStorage.st, task);
    *(void **)(battleContext + 0xc90c) = task;
    *(u8 **)&gBattleControl = battleContext;
}
