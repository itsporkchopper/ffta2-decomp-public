#include "item_data.h"
#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeRequestCachedWeaponAnimationLayerChangeArgumentFormatStorage[];
extern void *Unit_GetNthWeapon(void *, s32);
extern UnitActor *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_RequestCachedAnimationLayerChange(void *, UnitActor *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(UnitActor *, u32, void *, s32, s32);
s32 BattleScriptNative_RequestCachedWeaponAnimationLayerChange(void *vmContext, u32 functionId)
{
    s32 unitKey, cachedAnimationId, replacementAnimationId, useAuxiliaryGraphicsBuffer;
    void *weaponId;
    ItemDataRecord *itemData;
    UnitActor *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeRequestCachedWeaponAnimationLayerChangeArgumentFormatStorage, &unitKey, &cachedAnimationId, &replacementAnimationId, &useAuxiliaryGraphicsBuffer);
    weaponId = Unit_GetNthWeapon((void *)unitKey, 0);
    if (weaponId != 0) {
        itemData = ItemData_GetRecord((s32)weaponId);
        actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
        UnitActor_RequestCachedAnimationLayerChange(&Battle_GetContext()->actorManager, actor, 1, (u16)cachedAnimationId, itemData->spriteId, (u16)replacementAnimationId, 0, useAuxiliaryGraphicsBuffer, 0);
        if (useAuxiliaryGraphicsBuffer != 0) {
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(actor, (u16)cachedAnimationId, weaponId, 1, 0);
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(actor, (u16)cachedAnimationId, weaponId, 1, 1);
        } else {
            UnitActor_SetCachedAnimationLayerItemPaletteOffset(actor, (u16)cachedAnimationId, weaponId, 1, (actor->flags & 4) != 0);
        }
    }
    return 2;
}
