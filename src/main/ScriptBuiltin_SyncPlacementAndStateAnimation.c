#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinSyncPlacementAndStateAnimationArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 a);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, s32 b);
extern void UnitActor_QueueStateAnimationByUnit(u8 *a, s32 b, s32 c);
s32 ScriptBuiltin_SyncPlacementAndStateAnimation(void *self, u32 functionId)
{
    s32 a;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinSyncPlacementAndStateAnimationArgumentFormat, &a);
    UnitActor_SyncBattleSlotDirectionAndPlacement(a);
    t = 1;
    goto c1;
b1:
    ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
c1:
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto b1;
    UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
    t = 1;
    goto c2;
b2:
    ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
c2:
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto b2;
    return 2;
}
