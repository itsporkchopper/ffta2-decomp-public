#include "battle_action.h"
#include "script_vm.h"
extern const char gBattleScriptNativeGetActionTileArgumentFormat[];
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Battle_BuildAbilityTileList(void *, u32, u16, u16, s32, u8, u8, s32, s32);
extern void *Mem_AllocHeap5(u32);
extern void Mem_Free(void *);
typedef struct { u8 pad[8]; BattleActionResult *actionContext; } BattleScriptContextAccess;
s32 BattleScriptNative_GetActionTile(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 tileIndex, tileXOut, tileYOut;
    u8 countSourceTileX, countSourceTileY;
    u8 listSourceTileX, listSourceTileY;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionTileArgumentFormat, &tileIndex, &tileXOut, &tileYOut);
    if (tileIndex < 0) {
        BattleActionResult *actionContext;
        Unit_GetTilePosition(context->actionContext->actingUnit, &countSourceTileX, &countSourceTileY);
        actionContext = context->actionContext;
        vmView->intResult = Battle_BuildAbilityTileList(0, actionContext->actingUnit, actionContext->primaryWeaponId, actionContext->descriptor.abilityId, 1, countSourceTileX, countSourceTileY, (s8)actionContext->descriptor.targetTileX, (s8)actionContext->descriptor.targetTileY);
    } else {
        BattleActionResult *actionContext;
        s32 tileCount;
        u8 *tilePairs;
        vmView->intResult = 1;
        Unit_GetTilePosition(context->actionContext->actingUnit, &listSourceTileX, &listSourceTileY);
        actionContext = context->actionContext;
        tileCount = Battle_BuildAbilityTileList(0, actionContext->actingUnit, actionContext->primaryWeaponId, actionContext->descriptor.abilityId, 1, listSourceTileX, listSourceTileY, (s8)actionContext->descriptor.targetTileX, (s8)actionContext->descriptor.targetTileY);
        if (tileCount == 0) {
            vmView->intResult = 0;
        } else {
            tilePairs = Mem_AllocHeap5(tileCount * 2);
            actionContext = context->actionContext;
            tileCount = Battle_BuildAbilityTileList(tilePairs, actionContext->actingUnit, actionContext->primaryWeaponId, actionContext->descriptor.abilityId, 1, listSourceTileX, listSourceTileY, (s8)actionContext->descriptor.targetTileX, (s8)actionContext->descriptor.targetTileY);
            if (tileIndex >= tileCount) {
                vmView->intResult = 0;
            } else {
                *(s32 *)tileXOut = ((u8 (*)[2])tilePairs)[tileIndex][0];
                *(s32 *)tileYOut = ((u8 (*)[2])tilePairs)[tileIndex][1];
                vmView->intResult = 1;
            }
            Mem_Free(tilePairs);
        }
    }
    return 2;
}
