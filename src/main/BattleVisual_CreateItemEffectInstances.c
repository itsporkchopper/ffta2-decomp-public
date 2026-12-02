#include "battle_action.h"
#pragma opt_strength_reduction off

typedef struct { void *effectHandle; u32 b; u32 c; } ItemEffectResourceEntry;
typedef struct { s32 entryCount; ItemEffectResourceEntry entries[1]; } ItemEffectResourceList;

extern void EfxPool_ApplyDirectionFlags(u32 *out, u32 direction);
extern void EfxPool_CreateInstanceFromArguments(void *handle, void *attachmentSignalCallbackAddress, u32 z, u32 cameraFocusTileX, u32 cameraFocusTileY, u32 x);
extern s32 BattleVisual_ItemEffectNoOpCallback(void);

s32 BattleVisual_CreateItemEffectInstances(BattleActionResult *actionContext, ItemEffectResourceList *itemEffectResources)
{
    u32 directionFlags = 0;
    s32 i;
    EfxPool_ApplyDirectionFlags(&directionFlags, actionContext->facingDirection);
    i = 0;
    goto cond;
body:
    EfxPool_CreateInstanceFromArguments(itemEffectResources->entries[i].effectHandle, BattleVisual_ItemEffectNoOpCallback, 0, actionContext->descriptor.targetTileX, actionContext->descriptor.targetTileY, directionFlags);
    i++;
cond:
    if (i < itemEffectResources->entryCount) goto body;
    return -1;
}
