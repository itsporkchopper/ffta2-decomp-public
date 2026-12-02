#include "battle_context.h"
#include "save_data.h"
#include "script_vm.h"
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(SaveMapObjectTileData *);
extern void BattleMapObject_EnableAllTileAuxPlaybackOverrides(u8 *);
extern void BattleMapObject_RefreshAuxPlayback(u8 *);
extern BattleContext *Battle_GetContext(void);
extern const char gBattleMapObjectReadTileDataLowNibblesArgumentFormat[];
extern const char gBattleMapObjectReadTileDataNibbleTwoArgumentFormat[];
extern const char gBattleMapObjectReadTileDataNibbleThreeArgumentFormat[];
extern const char gBattleMapObjectReadTileDataBitSixteenArgumentFormat[];
extern const char gBattleMapObjectIsTileAuxPlaybackAllowedArgumentFormat[];
extern const char gBattleMapObjectReadTileDataHighByteArgumentFormat[];

s32 BattleMapObject_DispatchScriptBuiltin(void *vmContext, u32 functionId)
{
    ScriptVm *vm = vmContext;
    SaveMapObjectTileData *tileData;
    u32 *nibble0Out;
    u32 *nibble1Out;
    SaveMapObjectTileData *nibbleTwoTileData;
    SaveMapObjectTileData *nibbleThreeTileData;
    SaveMapObjectTileData *bitSixteenTileData;
    SaveMapObjectTileData *auxPlaybackTileData;
    SaveMapObjectTileData *highByteTileData;

    u32 builtinIndex = functionId - 0xc00;
    switch (builtinIndex) {
    case 0:
        ScriptVm_ReadArguments(vm, gBattleMapObjectReadTileDataLowNibblesArgumentFormat, &tileData, &nibble0Out, &nibble1Out);
        *nibble0Out = tileData->tileX;
        *nibble1Out = tileData->tileY;
        return 2;
    case 1:
        ScriptVm_ReadArguments(vm, gBattleMapObjectReadTileDataNibbleTwoArgumentFormat, &nibbleTwoTileData);
        vm->intResult = nibbleTwoTileData->auxPlaybackSelector;
        return 2;
    case 2:
        ScriptVm_ReadArguments(vm, gBattleMapObjectReadTileDataNibbleThreeArgumentFormat, &nibbleThreeTileData);
        vm->intResult = nibbleThreeTileData->groupId;
        return 2;
    case 3:
        ScriptVm_ReadArguments(vm, gBattleMapObjectReadTileDataBitSixteenArgumentFormat, &bitSixteenTileData);
        vm->intResult = bitSixteenTileData->isAllocated;
        return 2;
    case 4:
        ScriptVm_ReadArguments(vm, gBattleMapObjectIsTileAuxPlaybackAllowedArgumentFormat, &auxPlaybackTileData);
        vm->intResult = BattleMapObject_IsTileAuxPlaybackAllowed(auxPlaybackTileData);
        return 2;
    case 5:
        ScriptVm_ReadArguments(vm, gBattleMapObjectReadTileDataHighByteArgumentFormat, &highByteTileData);
        vm->intResult = highByteTileData->unk_bits24;
        return 2;
    case 6:
        BattleMapObject_EnableAllTileAuxPlaybackOverrides(Battle_GetContext()->mapObjectManager);
        return 2;
    case 7:
        BattleMapObject_RefreshAuxPlayback(Battle_GetContext()->mapObjectManager);
        return 2;
    default:
        return ScriptVm_DispatchBuiltin(vmContext, functionId);
    }
}
