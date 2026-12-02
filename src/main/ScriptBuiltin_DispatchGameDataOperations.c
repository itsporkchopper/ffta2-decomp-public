#include "ability_data.h"
#include "item_data.h"
#include "unit_data.h"
#include "unit_actor.h"
#include "save_data.h"
#include "battle_context.h"
#include "script_vm.h"
extern s32 ScriptBuiltin_DispatchUnitDataQueries(void *vmContext, u32 operationCode);
typedef struct { u32 v : 1; } BF_u32_0_1;
typedef struct { u32 p : 10; u32 v : 1; } BF_u32_10_1;
typedef struct { u32 p : 11; u32 v : 1; } BF_u32_11_1;
typedef struct { u32 p : 12; u32 v : 1; } BF_u32_12_1;
typedef struct { u32 p : 13; u32 v : 1; } BF_u32_13_1;
typedef struct { u32 p : 14; u32 v : 1; } BF_u32_14_1;
typedef struct { u32 p : 15; u32 v : 1; } BF_u32_15_1;
typedef struct { u32 p : 16; u32 v : 1; } BF_u32_16_1;
typedef struct { u32 p : 17; u32 v : 1; } BF_u32_17_1;
typedef struct { u32 p : 18; u32 v : 1; } BF_u32_18_1;
typedef struct { u32 p : 19; u32 v : 1; } BF_u32_19_1;
typedef struct { u32 p : 1; u32 v : 1; } BF_u32_1_1;
typedef struct { u32 p : 28; u32 v : 1; } BF_u32_28_1;
typedef struct { u32 p : 2; u32 v : 1; } BF_u32_2_1;
typedef struct { u32 p : 3; u32 v : 1; } BF_u32_3_1;
typedef struct { u32 p : 4; u32 v : 1; } BF_u32_4_1;
typedef struct { u32 p : 5; u32 v : 1; } BF_u32_5_1;
typedef struct { u32 p : 6; u32 v : 1; } BF_u32_6_1;
typedef struct { u32 p : 7; u32 v : 1; } BF_u32_7_1;
typedef struct { u32 p : 8; u32 v : 1; } BF_u32_8_1;
typedef struct { u32 p : 9; u32 v : 1; } BF_u32_9_1;
typedef struct { u8 v : 1; } BF_u8_0_1;
typedef struct { u8 p : 1; u8 v : 1; } BF_u8_1_1;
typedef struct { u8 p : 2; u8 v : 1; } BF_u8_2_1;
typedef struct { u8 p : 3; u8 v : 1; } BF_u8_3_1;
typedef struct { u8 p : 4; u8 v : 1; } BF_u8_4_1;
typedef struct { u8 p : 5; u8 v : 1; } BF_u8_5_1;
typedef struct { u8 p : 6; u8 v : 1; } BF_u8_6_1;
typedef struct { u8 p : 7; u8 v : 1; } BF_u8_7_1;
extern const char gScriptBuiltinUnitProperty9QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty4QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty5QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty6QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty10QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty11QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty14QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty15QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty16QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty20QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty21QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty22QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty23QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty24QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty25QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty26QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty27QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty28QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty29QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty30QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty31QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty32QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty33QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty34QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty35QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty36QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty37IndexedQueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty2QueryArgumentFormat[];
extern const char gScriptBuiltinUnitFlagTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty9RawStorageWriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty4WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty5WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty6WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty10WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty11WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty14WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty15WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty16WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty20WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty21WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty22WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty23WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty24WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty25WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty26WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty27WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty28WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty29WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty30WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty31WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty32WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty33WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty34WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty35WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty36WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8RawStorageWriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty37IndexedWriteArgumentFormat[];
extern const char gScriptBuiltinUnitFlagChangeArgumentFormat[];
extern const char gScriptBuiltinUnitProperty40QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty41QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask1SetTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask4SetTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask1ClearTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask2SetTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask16SetTestArgumentFormat[];
extern const char gScriptBuiltinNonemptyUnitProperty8Mask8TestArgumentFormat[];
extern const char gScriptBuiltinUnitKoStatusTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask32SetTestArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask512SetTestArgumentFormat[];
extern const char gScriptBuiltinHasItemClassPermissionOverrideArgumentFormat[];
extern const char gScriptBuiltinUnitProperty8Mask1024SetTestArgumentFormat[];
extern const char gScriptBuiltinGameDataOperation1715ArgumentFormat[];
extern const char gScriptBuiltinCountUnitsBySelectionMaskArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty44QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty45QueryArgumentFormat[];
extern const char gScriptBuiltinReadUnitTilePositionArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty48QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty49QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty50QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty51QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty68UnitQueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty53QueryArgumentFormat[];
extern const char gScriptBuiltinUnitProperty39IndexedQueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty56QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty57QueryArgumentFormat[];
extern const char gScriptBuiltinGetFirstBattleRelationPartnerArgumentFormat[];
extern const char gScriptBuiltinGetSecondBattleRelationPartnerArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty65IndexedByteReadArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty64IndexedQueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty59QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty60QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty61QueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty62QueryArgumentFormat[];
extern const char gScriptBuiltinUnitDisplacementBlockedQueryArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty44WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty45WriteArgumentFormat[];
extern const char gScriptBuiltinWriteUnitTilePositionArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty48WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty49WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty50WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty51WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty68UnitWriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty53WriteArgumentFormat[];
extern const char gScriptBuiltinUnitProperty39IndexedWriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty56WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty57WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty65IndexedByteWriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty64IndexedWriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty59WriteArgumentFormat[];
extern const char gScriptBuiltinSetFirstBattleRelationPartnerArgumentFormat[];
extern const char gScriptBuiltinSetSecondBattleRelationPartnerArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty60WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty61WriteArgumentFormat[];
extern const char gScriptBuiltinUnitBattleSlotProperty62WriteArgumentFormat[];
extern const char gScriptBuiltinRecordSavedSelectorAssociationArgumentFormat[];
extern const char gScriptBuiltinCountActorsByUnitFlagMaskArgumentFormat[];
extern const char gScriptBuiltinTileToUnitWorldPositionArgumentFormat[];
extern const char gScriptBuiltinGetUnitContextSelectedWeaponArgumentFormat[];
extern const char gScriptBuiltinQueryIndexedTwoBitRecordArgumentFormat[];
extern const char gScriptBuiltinUnitFlagRecordHighBitQueryArgumentFormat[];
extern const char gScriptBuiltinGetUnitFlagRecordCounterIndexArgumentFormat[];
extern const char gScriptBuiltinUnequipFirstMatchingUnitItemArgumentFormat[];
extern const char gScriptBuiltinFindReciprocalFlagRelationPartnerArgumentFormat[];
extern const char gScriptBuiltinSetUnitReadinessToOneHundredArgumentFormat[];
extern const char gScriptBuiltinClearUnitReadinessArgumentFormat[];
extern const char gScriptBuiltinClearUnitBattleRelationsArgumentFormat[];
extern const char gScriptBuiltinGameDataOperation1704ArgumentFormat[];
extern const char gScriptBuiltinHasCollectedUnitWithinOneTileArgumentFormat[];
extern const char gScriptBuiltinUnitTileFlagsMask18QueryArgumentFormat[];
extern const char gScriptBuiltinCompareUnitSurfaceHeightArgumentFormat[];
extern const char gScriptBuiltinIsUnitTileTraversableArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2304ArgumentFormat[];
extern const char gScriptBuiltinGetItemSortKeyArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2306ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2307ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2308ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2309ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2310ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2311ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2312ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2313ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2314ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2315ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2316ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2317ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2318ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2319ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2320ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2321ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2322ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2323ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2324ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2325ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2326ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2327ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2328ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2329ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2330ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2331ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2332ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2333ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2334ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2335ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2336ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2337ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2338ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2339ArgumentFormat[];
extern const char gScriptBuiltinItemRecordQueryOperation2340ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2560ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2561ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2562ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2563ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2564ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2565ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2566ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2567ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2568ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2569ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordByte14QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordByte15QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordIndexedByte16QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordIndexedByte17QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordIndexedByte18QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordIndexedByte19QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag0QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag1QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag2QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag3QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag4QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag5QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag6QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag7QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag8QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag9QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag10QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag11QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag12QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag13QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag14QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag15QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordFlag16QueryArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2593ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2594ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2595ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2596ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2597ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2598ArgumentFormat[];
extern const char gScriptBuiltinAbilityRecordQueryOperation2599ArgumentFormat[];
extern const char gScriptBuiltinGetInventoryOwnedCountArgumentFormat[];
extern const char gScriptBuiltinGameDataOperation2817ArgumentFormat[];
extern const char gScriptBuiltinGetStockRecordItemAtIndexArgumentFormat[];
extern const char gScriptBuiltinGetRandomStockRecordItemArgumentFormat[];
extern const char gScriptBuiltinStockRecordItemQueryOperation2825ArgumentFormat[];
extern const char gScriptBuiltinGetReverseIndexedStockItemArgumentFormat[];
extern const char gScriptBuiltinAdjustInventoryQuantityArgumentFormat[];
extern const char gScriptBuiltinAdjustBoundedIntCounterArgumentFormat[];
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 Map_GetMovementSurfaceHeight();
extern s32 SystemData_TestTable20Record204EvenBit();
extern s32 Unit_IsDisplacementBlocked();
extern s32 Unit_IsTileTraversable(s32, s8, s8);
extern s32 UnitActor_GetUnit();
extern s32 Unit_SetFirstBattleRelationPartner();
extern s32 Unit_GetFirstBattleRelationPartner();
extern s32 Unit_GetSecondBattleRelationPartner();
extern s32 Unit_SetSecondBattleRelationPartner();
extern s32 Unit_GetNthWeapon();
extern s32 Unit_ClearBattleRelations();
extern s32 Unit_FindReciprocalFlagRelationPartner();
extern s32 Battle_ClearCollectedUnitInvisibleStatus();
extern s32 Battle_SetUnitReadinessToOneHundred();
extern s32 Battle_ClearUnitReadiness();
extern s32 Battle_HasCollectedUnitWithinOneTile();
extern BattleContext *Battle_GetContext(void);
extern s32 ScriptBuiltin_GameDataQueryB07ReturnZero();
extern s32 ScriptBuiltin_ReturnZeroForGameDataOperation2824();
extern s32 BitArray_Test();
extern s32 BitArray_Set();
extern s32 Map_GetTileInfo();
extern s32 Unit_RecordSavedSelectorAssociationFromBattleSlot();
extern s32 Battle_HasUnitPlacementCapacity();
extern s32 Unit_GetProperty();
extern s32 Unit_HasItemClassPermissionOverride();
extern s32 Unit_GetBattleSlotProperty();
extern s32 Battle_GetUnitBySlotIndex();
extern s32 Unit_TestFlagSafe();
extern s32 Battle_CountUnitMatches();
extern s32 UnitList_CollectUnits();
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk();
extern s32 SaveData_AdjustBoundedIntCounter();
extern s32 ScriptBuiltin_WriteEntryPlacementTileOutputs();
extern s32 Unit_GetStockRecordItemAtIndex();
extern s32 Unit_GetRandomItemFromStockRecord();
extern s32 Unit_GetReverseIndexedStockItem();
extern s32 Inventory_AdjustQuantity(u16, s8);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern s32 Unit_UnequipFirstMatchingItem();
static inline s32 hf(s32 unit, s32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
static inline s32 hz(s32 unit, s32 propertyId) { return Unit_GetProperty(unit, propertyId) == 0; }
s32 ScriptBuiltin_DispatchGameDataOperations(void *vmContext, u32 operationCode)
{
    ScriptVm *scriptContext = vmContext;
    struct { s32 tileYOperand, tileXOperand, valueOperand, relatedUnitOperand, unitOperand; s32 flagQueryTileInfo[3]; s32 heightQueryTileInfo[3]; } operationScratch;
    switch (operationCode) {
    case 0x600: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty9QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 9);
        return 2;
    }
    case 0x601: {
        scriptContext->intResult = 0;
        return 2;
    }
    case 0x602: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty4QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 4);
        return 2;
    }
    case 0x603: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty5QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 5);
        return 2;
    }
    case 0x604: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty6QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 6);
        return 2;
    }
    case 0x605: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty10QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 10);
        return 2;
    }
    case 0x606: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty11QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 11);
        return 2;
    }
    case 0x607: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty14QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 14);
        return 2;
    }
    case 0x608: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty15QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 15);
        return 2;
    }
    case 0x609: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty16QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 16);
        return 2;
    }
    case 0x60a: {
        scriptContext->intResult = 0;
        return 2;
    }
    case 0x60c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty20QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 20);
        return 2;
    }
    case 0x60d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty21QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 21);
        return 2;
    }
    case 0x60e: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty22QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 22);
        return 2;
    }
    case 0x60f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty23QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 23);
        return 2;
    }
    case 0x610: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty24QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 24);
        return 2;
    }
    case 0x611: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty25QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 25);
        return 2;
    }
    case 0x612: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty26QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 26);
        return 2;
    }
    case 0x613: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty27QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 27);
        return 2;
    }
    case 0x614: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty28QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 28);
        return 2;
    }
    case 0x615: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty29QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 29);
        return 2;
    }
    case 0x616: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty30QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 30);
        return 2;
    }
    case 0x617: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty31QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 31);
        return 2;
    }
    case 0x618: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty32QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 32);
        return 2;
    }
    case 0x619: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty33QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 33);
        return 2;
    }
    case 0x61a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty34QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 34);
        return 2;
    }
    case 0x61b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty35QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 35);
        return 2;
    }
    case 0x61c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty36QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 36);
        return 2;
    }
    case 0x61d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 8);
        return 2;
    }
    case 0x61e: {
        s32 equipmentQueryUnit;
        s32 equipmentSlotIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty37IndexedQueryArgumentFormat, &equipmentQueryUnit, &equipmentSlotIndex);
        scriptContext->intResult = ((s16 *)Unit_GetProperty(equipmentQueryUnit, 37))[equipmentSlotIndex];
        return 2;
    }
    case 0x61f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty2QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 2);
        return 2;
    }
    case 0x620: {
        s32 flagTestUnit;
        s32 testedFlagIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitFlagTestArgumentFormat, &flagTestUnit, &testedFlagIndex);
        scriptContext->intResult = Unit_TestFlagSafe(flagTestUnit, testedFlagIndex);
        return 2;
    }
    case 0x630: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty9RawStorageWriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0xc) = operationScratch.valueOperand;
        return 2;
    }
    case 0x631: {
        scriptContext->intResult = 0;
        return 2;
    }
    case 0x632: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty4WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x5) = operationScratch.valueOperand;
        return 2;
    }
    case 0x633: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty5WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x7) = operationScratch.valueOperand;
        return 2;
    }
    case 0x634: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty6WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x6) = operationScratch.valueOperand;
        return 2;
    }
    case 0x635: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty10WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0xe) = operationScratch.valueOperand;
        return 2;
    }
    case 0x636: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty11WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0xf) = operationScratch.valueOperand;
        return 2;
    }
    case 0x637: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty14WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x1a) = operationScratch.valueOperand;
        return 2;
    }
    case 0x638: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty15WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x1b) = operationScratch.valueOperand;
        return 2;
    }
    case 0x639: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty16WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x14) = operationScratch.valueOperand;
        return 2;
    }
    case 0x63a: {
        scriptContext->intResult = 0;
        return 2;
    }
    case 0x63c: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty20WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x1d) = operationScratch.valueOperand;
        return 2;
    }
    case 0x63d: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty21WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x1e) = operationScratch.valueOperand;
        return 2;
    }
    case 0x63e: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty22WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x1f) = operationScratch.valueOperand;
        return 2;
    }
    case 0x63f: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty23WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x20) = operationScratch.valueOperand;
        return 2;
    }
    case 0x640: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty24WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x21) = operationScratch.valueOperand;
        return 2;
    }
    case 0x641: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty25WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x22) = operationScratch.valueOperand;
        return 2;
    }
    case 0x642: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty26WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x23) = operationScratch.valueOperand;
        return 2;
    }
    case 0x643: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty27WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x24) = operationScratch.valueOperand;
        return 2;
    }
    case 0x644: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty28WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)operationScratch.unitOperand + 0x25) = operationScratch.valueOperand;
        return 2;
    }
    case 0x645: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty29WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x34) = operationScratch.valueOperand;
        return 2;
    }
    case 0x646: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty30WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x36) = operationScratch.valueOperand;
        return 2;
    }
    case 0x647: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty31WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x38) = operationScratch.valueOperand;
        return 2;
    }
    case 0x648: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty32WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x3a) = operationScratch.valueOperand;
        return 2;
    }
    case 0x649: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty33WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x3c) = operationScratch.valueOperand;
        return 2;
    }
    case 0x64a: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty34WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x3e) = operationScratch.valueOperand;
        return 2;
    }
    case 0x64b: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty35WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x40) = operationScratch.valueOperand;
        return 2;
    }
    case 0x64c: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty36WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0x42) = operationScratch.valueOperand;
        return 2;
    }
    case 0x64d: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8RawStorageWriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)operationScratch.unitOperand + 0xa) = operationScratch.valueOperand;
        return 2;
    }
    case 0x64e: {
        s32 equipmentItemId;
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty37IndexedWriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand, &equipmentItemId);
        ((u16 *)((u8 *)operationScratch.unitOperand + 0x44))[operationScratch.valueOperand] = equipmentItemId;
        return 2;
    }
    case 0x64f: {
        s32 changedFlagIndex;
        s32 requestedFlagState;
        s32 suppressDirectFlagWrite;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitFlagChangeArgumentFormat, &operationScratch.unitOperand, &changedFlagIndex, &requestedFlagState, &suppressDirectFlagWrite);
        if (operationScratch.unitOperand != 0) {
            s32 unitFlagBitset = Unit_GetProperty(operationScratch.unitOperand, 0x27);
            if (requestedFlagState != 0) {
                if (BitArray_Test(unitFlagBitset, changedFlagIndex) == 0) BitArray_Set(Battle_GetContext()->calcRuntime.unitFlagAdditionBits, changedFlagIndex, 1);
                BitArray_Set(Battle_GetContext()->calcRuntime.unitFlagRemovalBits, changedFlagIndex, 0);
            } else {
                BitArray_Set(Battle_GetContext()->calcRuntime.unitFlagAdditionBits, changedFlagIndex, 0);
                if (BitArray_Test(unitFlagBitset, changedFlagIndex) != 0) BitArray_Set(Battle_GetContext()->calcRuntime.unitFlagRemovalBits, changedFlagIndex, 1);
            }
            if (suppressDirectFlagWrite == 0) {
                if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
                BitArray_Set(unitFlagBitset, changedFlagIndex, requestedFlagState);
            }
        }
        return 2;
    }
    case 0x621: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty40QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 40);
        return 2;
    }
    case 0x622: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty41QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetProperty(operationScratch.unitOperand, 41);
        return 2;
    }
    case 0x623: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask1SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & UNIT_FLAG_ENEMY_SIDE) != 0);
        return 2;
    }
    case 0x624: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask4SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & UNIT_FLAG_GUEST) != 0);
        return 2;
    }
    case 0x625: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask1ClearTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = !hf(operationScratch.unitOperand, 1);
        return 2;
    }
    case 0x626: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask2SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & 0x2) != 0);
        return 2;
    }
    case 0x627: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask16SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & 0x10) != 0);
        return 2;
    }
    case 0x628: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinNonemptyUnitProperty8Mask8TestArgumentFormat, &operationScratch.unitOperand);
        if (hz(operationScratch.unitOperand, 6)) scriptContext->intResult = 0;
        else scriptContext->intResult = (Unit_GetProperty(operationScratch.unitOperand, 8) & 8) != 0;
        return 2;
    }
    case 0x629: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitKoStatusTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_TestFlagSafe(operationScratch.unitOperand, 1);
        return 2;
    }
    case 0x62a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask32SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & 0x20) != 0);
        return 2;
    }
    case 0x62b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask512SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & 0x200) != 0);
        return 2;
    }
    case 0x62c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinHasItemClassPermissionOverrideArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_HasItemClassPermissionOverride(operationScratch.unitOperand);
        return 2;
    }
    case 0x62d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty8Mask1024SetTestArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = ((Unit_GetProperty(operationScratch.unitOperand, 8) & 0x400) != 0);
        return 2;
    }
    case 0x6b2: {
        ScriptBuiltin_WriteEntryPlacementTileOutputs(scriptContext);
        return 2;
    }
    case 0x6b3: {
        s32 unit, res, unitFlagsBits0And2And5Clear, unitFlagsBits0And2Clear;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGameDataOperation1715ArgumentFormat, &operationScratch.unitOperand);
        unit = operationScratch.unitOperand;
        unitFlagsBits0And2And5Clear = 0;
        res = 1;
        unitFlagsBits0And2Clear = 0;
        if (!hf(unit, 1)) {
            if (!hf(unit, 4)) unitFlagsBits0And2Clear = 1;
        }
        if (unitFlagsBits0And2Clear != 0) {
            if (!hf(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
        }
        if (unitFlagsBits0And2And5Clear == 0) {
            if (Unit_GetProperty(unit, 4) != 2) res = 0;
        }
        scriptContext->intResult = res;
        return 2;
    }
    case 0x6b5: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinCountUnitsBySelectionMaskArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = 0;
        if ((operationScratch.valueOperand & 1) != 0 && (operationScratch.valueOperand & 2) != 0) scriptContext->intResult = Battle_CountUnitMatches(7, 1, 0, 1);
        else if ((operationScratch.valueOperand & 1) != 0) scriptContext->intResult = Battle_CountUnitMatches(5, 1, 0, 1);
        else if ((operationScratch.valueOperand & 2) != 0) scriptContext->intResult = Battle_CountUnitMatches(2, 1, 0, 1);
        return 2;
    }
    case 0x660: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty44QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 44);
        return 2;
    }
    case 0x661: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty45QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 45);
        return 2;
    }
    case 0x662: {
        s32 tileXOutputAddress;
        s32 tileYOutputAddress;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinReadUnitTilePositionArgumentFormat, &operationScratch.unitOperand, &tileXOutputAddress, &tileYOutputAddress);
        *(s32 *)((u8 *)tileXOutputAddress + 0x0) = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 46);
        *(s32 *)((u8 *)tileYOutputAddress + 0x0) = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 47);
        return 2;
    }
    case 0x663: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty48QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 48);
        return 2;
    }
    case 0x664: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty49QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 49);
        return 2;
    }
    case 0x665: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty50QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 50);
        return 2;
    }
    case 0x666: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty51QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 51);
        return 2;
    }
    case 0x667: {
        s32 linkedSlotIndexPlusOne;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty68UnitQueryArgumentFormat, &operationScratch.unitOperand);
        linkedSlotIndexPlusOne = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x44);
        scriptContext->intResult = linkedSlotIndexPlusOne;
        if (linkedSlotIndexPlusOne != 0) scriptContext->intResult = Battle_GetUnitBySlotIndex(linkedSlotIndexPlusOne);
        return 2;
    }
    case 0x668: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty53QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 53);
        return 2;
    }
    case 0x669: {
        s32 statusWordIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty39IndexedQueryArgumentFormat, &operationScratch.unitOperand, &statusWordIndex);
        scriptContext->intResult = ((s32 *)Unit_GetProperty(operationScratch.unitOperand, 39))[statusWordIndex];
        return 2;
    }
    case 0x66a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty56QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 56);
        return 2;
    }
    case 0x66b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty57QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 57);
        return 2;
    }
    case 0x66c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetFirstBattleRelationPartnerArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetFirstBattleRelationPartner(operationScratch.unitOperand);
        return 2;
    }
    case 0x66d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetSecondBattleRelationPartnerArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetSecondBattleRelationPartner(operationScratch.unitOperand);
        return 2;
    }
    case 0x66f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty65IndexedByteReadArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        scriptContext->intResult = ((u8 *)operationScratch.valueOperand)[Unit_GetBattleSlotProperty(operationScratch.unitOperand, 65)];
        return 2;
    }
    case 0x670: {
        s32 statusCounterIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty64IndexedQueryArgumentFormat, &operationScratch.unitOperand, &statusCounterIndex);
        scriptContext->intResult = ((u8 *)Unit_GetBattleSlotProperty(operationScratch.unitOperand, 64))[statusCounterIndex];
        return 2;
    }
    case 0x671: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty59QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 59);
        return 2;
    }
    case 0x672: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty60QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 60);
        return 2;
    }
    case 0x673: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty61QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 61);
        return 2;
    }
    case 0x674: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty62QueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 62);
        return 2;
    }
    case 0x675: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitDisplacementBlockedQueryArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_IsDisplacementBlocked(operationScratch.unitOperand);
        return 2;
    }
    case 0x680: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty44WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x4) = operationScratch.valueOperand;
        return 2;
    }
    case 0x681: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty45WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x6) = operationScratch.valueOperand;
        return 2;
    }
    case 0x682: {
        s32 unitBattleSlot;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinWriteUnitTilePositionArgumentFormat, &operationScratch.unitOperand, &operationScratch.tileXOperand, &operationScratch.tileYOperand);
        unitBattleSlot = Unit_GetProperty(operationScratch.unitOperand, 1);
        *(u8 *)((u8 *)unitBattleSlot + 0x8) = operationScratch.tileXOperand;
        *(u8 *)((u8 *)unitBattleSlot + 0x9) = operationScratch.tileYOperand;
        return 2;
    }
    case 0x683: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty48WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0xa) = operationScratch.valueOperand;
        return 2;
    }
    case 0x684: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty49WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0xb) = operationScratch.valueOperand;
        return 2;
    }
    case 0x685: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty50WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x12) = operationScratch.valueOperand;
        return 2;
    }
    case 0x686: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty51WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x10) = operationScratch.valueOperand;
        return 2;
    }
    case 0x687: {
        s32 slotLinkOwnerUnit;
        s32 slotLinkedUnit;
        u8 *slotLinkOwnerBattleSlot;
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty68UnitWriteArgumentFormat, &slotLinkOwnerUnit, &slotLinkedUnit);
        slotLinkOwnerBattleSlot = (u8 *)Unit_GetProperty(slotLinkOwnerUnit, 1);
        if (slotLinkedUnit == 0) slotLinkOwnerBattleSlot[0x23] = 0;
        else slotLinkOwnerBattleSlot[0x23] = Unit_GetProperty(slotLinkedUnit, 2);
        return 2;
    }
    case 0x688: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty53WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0xc) = operationScratch.valueOperand;
        return 2;
    }
    case 0x689: {
        s32 statusWordValue;
        s32 statusWordIndex;
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitProperty39IndexedWriteArgumentFormat, &operationScratch.unitOperand, &statusWordIndex, &statusWordValue);
        ((s32 *)((u8 *)operationScratch.unitOperand + 0x28))[statusWordIndex] = statusWordValue;
        return 2;
    }
    case 0x68a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty56WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(s32 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x14) = operationScratch.valueOperand;
        return 2;
    }
    case 0x68b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty57WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u16 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x18) = operationScratch.valueOperand;
        return 2;
    }
    case 0x68f: {
        s32 indexedByteValue;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty65IndexedByteWriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand, &indexedByteValue);
        if (!hz(operationScratch.unitOperand, 6)) {
            if (!hf(operationScratch.unitOperand, 0x20)) {
                ((u8 *)operationScratch.valueOperand)[Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x41)] = indexedByteValue;
            }
        }
        return 2;
    }
    case 0x690: {
        s32 slotByteWriteIndex;
        s32 slotByteValue;
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty64IndexedWriteArgumentFormat, &operationScratch.unitOperand, &slotByteWriteIndex, &slotByteValue);
        ((u8 *)Unit_GetBattleSlotProperty(operationScratch.unitOperand, 64))[slotByteWriteIndex] = slotByteValue;
        return 2;
    }
    case 0x692: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty59WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x1c) = operationScratch.valueOperand;
        return 2;
    }
    case 0x693: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinSetFirstBattleRelationPartnerArgumentFormat, &operationScratch.unitOperand, &operationScratch.relatedUnitOperand);
        Unit_SetFirstBattleRelationPartner(operationScratch.unitOperand, operationScratch.relatedUnitOperand);
        return 2;
    }
    case 0x694: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinSetSecondBattleRelationPartnerArgumentFormat, &operationScratch.unitOperand, &operationScratch.relatedUnitOperand);
        Unit_SetSecondBattleRelationPartner(operationScratch.unitOperand, operationScratch.relatedUnitOperand);
        return 2;
    }
    case 0x695: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty60WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x1e) = operationScratch.valueOperand;
        return 2;
    }
    case 0x696: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty61WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x1f) = operationScratch.valueOperand;
        return 2;
    }
    case 0x697: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitBattleSlotProperty62WriteArgumentFormat, &operationScratch.unitOperand, &operationScratch.valueOperand);
        *(u8 *)((u8 *)Unit_GetProperty(operationScratch.unitOperand, 1) + 0x20) = operationScratch.valueOperand;
        return 2;
    }
    case 0x698: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinRecordSavedSelectorAssociationArgumentFormat, &operationScratch.unitOperand, &operationScratch.relatedUnitOperand);
        Unit_RecordSavedSelectorAssociationFromBattleSlot(Unit_GetProperty(operationScratch.unitOperand, 1), (Unit_GetProperty(operationScratch.relatedUnitOperand, 2) & 0xff));
        return 2;
    }
    case 0x6a0: {
        s32 actorSelectionMask;
        UnitActor *actorNode;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinCountActorsByUnitFlagMaskArgumentFormat, &actorSelectionMask);
        scriptContext->intResult = 0;
        actorNode = Battle_GetContext()->actorManager.activeActorHead;
        goto cond;
    body:
        if (hf(UnitActor_GetUnit(actorNode), 0x20) == 0) {
            if (actorSelectionMask & 1) {
                if (hf(UnitActor_GetUnit(actorNode), 1) == 0) scriptContext->intResult += 1;
            }
            if (actorSelectionMask & 2) {
                if (hf(UnitActor_GetUnit(actorNode), 1) != 0) scriptContext->intResult += 1;
            }
        }
        actorNode = actorNode->next;
    cond:
        if (actorNode != 0) goto body;
        return 2;
    }
    case 0x6a1: {
        s32 worldPositionTileX;
        s32 worldPositionTileY;
        s32 worldXOutputAddress;
        s32 worldHeightOutputAddress;
        s32 worldZOutputAddress;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinTileToUnitWorldPositionArgumentFormat, &operationScratch.unitOperand, &worldPositionTileX, &worldPositionTileY, &worldXOutputAddress, &worldHeightOutputAddress, &worldZOutputAddress);
        Map_GetTileInfo(operationScratch.heightQueryTileInfo, (u8)worldPositionTileX, (u8)worldPositionTileY);
        *(s32 *)worldHeightOutputAddress = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x45), operationScratch.heightQueryTileInfo);
        *(s32 *)worldXOutputAddress = (worldPositionTileX << 5) + 0x10;
        *(s32 *)worldZOutputAddress = (worldPositionTileY << 5) + 0x10;
        return 2;
    }
    case 0x6a2: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetUnitContextSelectedWeaponArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_GetNthWeapon(operationScratch.unitOperand, Battle_GetContext()->selectedWeaponIndex);
        return 2;
    }
    case 0x6a3: {
        s32 twoBitRecordId;
        s32 twoBitLookupIndex;
        s32 twoBitRecordBitset;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinQueryIndexedTwoBitRecordArgumentFormat, &twoBitRecordId, &twoBitLookupIndex);
        twoBitLookupIndex = twoBitLookupIndex << 1;
        twoBitRecordBitset = (s32)SystemData_GetIndexedTwoBitRecord(twoBitRecordId);
        scriptContext->intResult = 0;
        if (BitArray_Test(twoBitRecordBitset, twoBitLookupIndex) != 0) scriptContext->intResult |= 1;
        if (BitArray_Test(twoBitRecordBitset, twoBitLookupIndex + 1) != 0) scriptContext->intResult |= 2;
        return 2;
    }
    case 0x6b4: {
        s32 unitFlagRecordId;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitFlagRecordHighBitQueryArgumentFormat, &unitFlagRecordId);
        scriptContext->intResult = ((SystemData_GetUnitFlagRecord(unitFlagRecordId)->renderMode & 0x80) != 0);
        return 2;
    }
    case 0x6a4: {
        s32 unitFlagRecordId;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetUnitFlagRecordCounterIndexArgumentFormat, &unitFlagRecordId);
        scriptContext->intResult = SystemData_GetUnitFlagRecord(unitFlagRecordId)->counterIndex;
        return 2;
    }
    case 0x6a5: {
        s32 itemIdToUnequip;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnequipFirstMatchingUnitItemArgumentFormat, &operationScratch.unitOperand, &itemIdToUnequip);
        Unit_UnequipFirstMatchingItem(operationScratch.unitOperand, ((u32)(itemIdToUnequip << 16) >> 16));
        return 2;
    }
    case 0x6a6: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinFindReciprocalFlagRelationPartnerArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_FindReciprocalFlagRelationPartner(operationScratch.unitOperand);
        return 2;
    }
    case 0x68c: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinSetUnitReadinessToOneHundredArgumentFormat, &operationScratch.unitOperand);
        Battle_SetUnitReadinessToOneHundred(operationScratch.unitOperand);
        return 2;
    }
    case 0x68d: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinClearUnitReadinessArgumentFormat, &operationScratch.unitOperand);
        Battle_ClearUnitReadiness(operationScratch.unitOperand);
        return 2;
    }
    case 0x6a7: {
        if (scriptContext->restrictedMode != 0) *(s32 *)0 = 1;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinClearUnitBattleRelationsArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Unit_ClearBattleRelations(operationScratch.unitOperand);
        return 2;
    }
    case 0x6a8: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGameDataOperation1704ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = SystemData_TestTable20Record204EvenBit(operationScratch.valueOperand);
        return 2;
    }
    case 0x6a9: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinHasCollectedUnitWithinOneTileArgumentFormat, &operationScratch.unitOperand);
        scriptContext->intResult = Battle_HasCollectedUnitWithinOneTile(operationScratch.unitOperand);
        return 2;
    }
    case 0x6aa: {
        s32 unitTileX, unitTileY;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinUnitTileFlagsMask18QueryArgumentFormat, &operationScratch.unitOperand);
        unitTileX = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x2e) & 0xff;
        unitTileY = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x2f) & 0xff;
        if (Map_GetTileInfo(operationScratch.flagQueryTileInfo, unitTileX, unitTileY) == 0) scriptContext->intResult = 0;
        else scriptContext->intResult = (operationScratch.flagQueryTileInfo[1] & 0x12) != 0;
        return 2;
    }
    case 0x6ab: {
        s32 comparisonTileHeight;
        s32 movementProfile, surfaceWorldX, surfaceWorldZ, surfaceHeight;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinCompareUnitSurfaceHeightArgumentFormat, &operationScratch.unitOperand, &comparisonTileHeight);
        movementProfile = Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x45);
        surfaceWorldX = (Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x2e) << 5) + 0x10;
        surfaceWorldZ = (Unit_GetBattleSlotProperty(operationScratch.unitOperand, 0x2f) << 5) + 0x10;
        surfaceHeight = Map_GetMovementSurfaceHeight((s16)surfaceWorldX, (s16)surfaceWorldZ, movementProfile);
        if (surfaceHeight < (comparisonTileHeight << 4)) scriptContext->intResult = -1;
        else if (surfaceHeight > (comparisonTileHeight << 4)) scriptContext->intResult = 1;
        else scriptContext->intResult = 0;
        return 2;
    }
    case 0x6ac: {
        scriptContext->intResult = SaveData_GetSecondaryBlockThunk(scriptContext)->lastRecordedUnitCommandAbilityId;
        return 2;
    }
    case 0x6ad: {
        scriptContext->intResult = SaveData_GetSecondaryBlockThunk(scriptContext)->previousRecordedUnitCommandAbilityId;
        return 2;
    }
    case 0x6ae: {
        Battle_ClearCollectedUnitInvisibleStatus(scriptContext);
        return 2;
    }
    case 0x6af: {
        scriptContext->intResult = Battle_HasUnitPlacementCapacity(-1);
        return 2;
    }
    case 0x6b0: {
        scriptContext->intResult = UnitList_CollectUnits(9, 0, 0, 12);
        return 2;
    }
    case 0x6b1: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinIsUnitTileTraversableArgumentFormat, &operationScratch.unitOperand, &operationScratch.tileXOperand, &operationScratch.tileYOperand);
        scriptContext->intResult = Unit_IsTileTraversable(operationScratch.unitOperand, (u8)operationScratch.tileXOperand, (u8)operationScratch.tileYOperand);
        return 2;
    }
    case 0x900: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2304ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->type;
        return 2;
    }
    case 0x901: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetItemSortKeyArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->sortKey;
        return 2;
    }
    case 0x902: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2306ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_04;
        return 2;
    }
    case 0x903: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2307ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_05;
        return 2;
    }
    case 0x904: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2308ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->equipLocation;
        return 2;
    }
    case 0x905: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2309ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_07;
        return 2;
    }
    case 0x906: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2310ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->spriteId;
        return 2;
    }
    case 0x907: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2311ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->attackEffectId;
        return 2;
    }
    case 0x908: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2312ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->hitEffectId;
        return 2;
    }
    case 0x909: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2313ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->hitSoundId;
        return 2;
    }
    case 0x90a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2314ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->buyPrice;
        return 2;
    }
    case 0x90b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2315ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->sellPrice;
        return 2;
    }
    case 0x90c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2316ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_12;
        return 2;
    }
    case 0x90d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2317ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_13;
        return 2;
    }
    case 0x90e: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2318ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_14;
        return 2;
    }
    case 0x90f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2319ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_15;
        return 2;
    }
    case 0x910: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2320ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_16;
        return 2;
    }
    case 0x911: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2321ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_17;
        return 2;
    }
    case 0x912: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2322ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_18;
        return 2;
    }
    case 0x913: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2323ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_19;
        return 2;
    }
    case 0x914: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2324ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->unk_1a;
        return 2;
    }
    case 0x915: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2325ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->abilityIds[0];
        return 2;
    }
    case 0x916: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2326ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->abilityIds[1];
        return 2;
    }
    case 0x917: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2327ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->abilityIds[2];
        return 2;
    }
    case 0x918: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2328ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag00;
        return 2;
    }
    case 0x919: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2329ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag01;
        return 2;
    }
    case 0x91a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2330ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag02;
        return 2;
    }
    case 0x91b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2331ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag03;
        return 2;
    }
    case 0x91c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2332ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag04;
        return 2;
    }
    case 0x91d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2333ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag05;
        return 2;
    }
    case 0x91e: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2334ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag06;
        return 2;
    }
    case 0x91f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2335ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag07;
        return 2;
    }
    case 0x920: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2336ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag08;
        return 2;
    }
    case 0x921: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2337ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag09;
        return 2;
    }
    case 0x922: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2338ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag10;
        return 2;
    }
    case 0x923: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2339ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag11;
        return 2;
    }
    case 0x924: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinItemRecordQueryOperation2340ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = ItemData_GetRecord(operationScratch.valueOperand)->flags.bits.flag12;
        return 2;
    }
    case 0xa00: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2560ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->helpMessageId;
        return 2;
    }
    case 0xa01: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2561ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_02;
        return 2;
    }
    case 0xa02: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2562ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->baseCost;
        return 2;
    }
    case 0xa03: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2563ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_04;
        return 2;
    }
    case 0xa04: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2564ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_06;
        return 2;
    }
    case 0xa05: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2565ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->equipmentRequirement;
        return 2;
    }
    case 0xa06: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2566ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->conditionCode;
        return 2;
    }
    case 0xa07: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2567ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->areaKind;
        return 2;
    }
    case 0xa08: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2568ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->rangeTiles;
        return 2;
    }
    case 0xa09: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2569ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_0d;
        return 2;
    }
    case 0xa0a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordByte14QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_0e;
        return 2;
    }
    case 0xa0b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordByte15QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_0f;
        return 2;
    }
    case 0xa0c: {
        s32 eligibilityQueryAbilityId;
        s32 eligibilityEffectIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordIndexedByte16QueryArgumentFormat, &eligibilityQueryAbilityId, &eligibilityEffectIndex);
        switch (eligibilityEffectIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(eligibilityQueryAbilityId)->effects[0].eligibility; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(eligibilityQueryAbilityId)->effects[1].eligibility; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(eligibilityQueryAbilityId)->effects[2].eligibility; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(eligibilityQueryAbilityId)->effects[3].eligibility; break;
        }
        return 2;
    }
    case 0xa0d: {
        s32 operationQueryAbilityId;
        s32 operationEffectIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordIndexedByte17QueryArgumentFormat, &operationQueryAbilityId, &operationEffectIndex);
        switch (operationEffectIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(operationQueryAbilityId)->effects[0].operation; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(operationQueryAbilityId)->effects[1].operation; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(operationQueryAbilityId)->effects[2].operation; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(operationQueryAbilityId)->effects[3].operation; break;
        }
        return 2;
    }
    case 0xa0e: {
        s32 hitChanceQueryAbilityId;
        s32 hitChanceSlotIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordIndexedByte18QueryArgumentFormat, &hitChanceQueryAbilityId, &hitChanceSlotIndex);
        switch (hitChanceSlotIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(hitChanceQueryAbilityId)->effects[0].hitChance; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(hitChanceQueryAbilityId)->effects[1].hitChance; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(hitChanceQueryAbilityId)->effects[2].hitChance; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(hitChanceQueryAbilityId)->effects[3].hitChance; break;
        }
        return 2;
    }
    case 0xa0f: {
        s32 effectValueQueryAbilityId;
        s32 effectValueIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordIndexedByte19QueryArgumentFormat, &effectValueQueryAbilityId, &effectValueIndex);
        switch (effectValueIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(effectValueQueryAbilityId)->effects[0].effectValue; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(effectValueQueryAbilityId)->effects[1].effectValue; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(effectValueQueryAbilityId)->effects[2].effectValue; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(effectValueQueryAbilityId)->effects[3].effectValue; break;
        }
        return 2;
    }
    case 0xa10: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag0QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag00;
        return 2;
    }
    case 0xa11: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag1QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag01;
        return 2;
    }
    case 0xa12: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag2QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag02;
        return 2;
    }
    case 0xa13: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag3QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag03;
        return 2;
    }
    case 0xa14: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag4QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag04;
        return 2;
    }
    case 0xa15: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag5QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag05;
        return 2;
    }
    case 0xa16: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag6QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag06;
        return 2;
    }
    case 0xa17: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag7QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag07;
        return 2;
    }
    case 0xa18: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag8QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag08;
        return 2;
    }
    case 0xa19: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag9QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag09;
        return 2;
    }
    case 0xa1a: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag10QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag10;
        return 2;
    }
    case 0xa1b: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag11QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.appliesTemporaryPositionOverrides;
        return 2;
    }
    case 0xa1c: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag12QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag12;
        return 2;
    }
    case 0xa1d: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag13QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag13;
        return 2;
    }
    case 0xa1e: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag14QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag14;
        return 2;
    }
    case 0xa1f: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag15QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag15;
        return 2;
    }
    case 0xa20: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordFlag16QueryArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag16;
        return 2;
    }
    case 0xa21: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2593ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag17;
        return 2;
    }
    case 0xa22: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2594ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag18;
        return 2;
    }
    case 0xa23: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2595ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.flag19;
        return 2;
    }
    case 0xa24: {
        s32 learningRaceQueryAbilityId;
        s32 learningEntryIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2596ArgumentFormat, &learningRaceQueryAbilityId, &learningEntryIndex);
        switch (learningEntryIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(learningRaceQueryAbilityId)->learning[0].unk_00; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(learningRaceQueryAbilityId)->learning[1].unk_00; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(learningRaceQueryAbilityId)->learning[2].unk_00; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(learningRaceQueryAbilityId)->learning[3].unk_00; break;
        case 4: scriptContext->intResult = AbilityData_GetRecord(learningRaceQueryAbilityId)->learning[4].unk_00; break;
        }
        return 2;
    }
    case 0xa25: {
        s32 learningSlotByte1QueryAbilityId;
        s32 learningEntryIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2597ArgumentFormat, &learningSlotByte1QueryAbilityId, &learningEntryIndex);
        switch (learningEntryIndex) {
        case 0: scriptContext->intResult = AbilityData_GetRecord(learningSlotByte1QueryAbilityId)->learning[0].unk_01; break;
        case 1: scriptContext->intResult = AbilityData_GetRecord(learningSlotByte1QueryAbilityId)->learning[1].unk_01; break;
        case 2: scriptContext->intResult = AbilityData_GetRecord(learningSlotByte1QueryAbilityId)->learning[2].unk_01; break;
        case 3: scriptContext->intResult = AbilityData_GetRecord(learningSlotByte1QueryAbilityId)->learning[3].unk_01; break;
        case 4: scriptContext->intResult = AbilityData_GetRecord(learningSlotByte1QueryAbilityId)->learning[4].unk_01; break;
        }
        return 2;
    }
    case 0xa26: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2598ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->unk_30;
        return 2;
    }
    case 0xa27: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAbilityRecordQueryOperation2599ArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = AbilityData_GetRecord(operationScratch.valueOperand)->flags.bits.unk_28;
        return 2;
    }
    case 0xb00: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetInventoryOwnedCountArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = Inventory_GetOwnedCount(((u32)(operationScratch.valueOperand << 16) >> 16));
        return 2;
    }
    case 0xb01: {
        s32 valueInRange;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGameDataOperation2817ArgumentFormat, &operationScratch.valueOperand);
        valueInRange = 0;
        if ((u8)operationScratch.valueOperand >= 0x3d) {
            if ((u8)operationScratch.valueOperand <= 0x50) valueInRange = 1;
        }
        scriptContext->intResult = valueInRange;
        return 2;
    }
    case 0xb02: {
        s32 stockItemIndex;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetStockRecordItemAtIndexArgumentFormat, &operationScratch.valueOperand, &stockItemIndex);
        scriptContext->intResult = Unit_GetStockRecordItemAtIndex(operationScratch.valueOperand, stockItemIndex);
        return 2;
    }
    case 0xb03: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetRandomStockRecordItemArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = Unit_GetRandomItemFromStockRecord(operationScratch.valueOperand);
        return 2;
    }
    case 0xb09: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinStockRecordItemQueryOperation2825ArgumentFormat, &operationScratch.valueOperand, &operationScratch.tileXOperand);
        scriptContext->intResult = Unit_GetStockRecordItemAtIndex(operationScratch.valueOperand, operationScratch.tileXOperand);
        return 2;
    }
    case 0xb04: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinGetReverseIndexedStockItemArgumentFormat, &operationScratch.valueOperand);
        scriptContext->intResult = Unit_GetReverseIndexedStockItem(operationScratch.valueOperand);
        return 2;
    }
    case 0xb05: {
        s32 inventoryItemId;
        s32 inventoryQuantityDelta;
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAdjustInventoryQuantityArgumentFormat, &inventoryItemId, &inventoryQuantityDelta);
        Inventory_AdjustQuantity(inventoryItemId, inventoryQuantityDelta);
        return 2;
    }
    case 0xb06: {
        ScriptVm_ReadArguments(scriptContext, gScriptBuiltinAdjustBoundedIntCounterArgumentFormat, &operationScratch.valueOperand);
        SaveData_AdjustBoundedIntCounter(operationScratch.valueOperand);
        return 2;
    }
    case 0xb07: {
        scriptContext->intResult = ScriptBuiltin_GameDataQueryB07ReturnZero(scriptContext);
        return 2;
    }
    case 0xb08: {
        scriptContext->intResult = ScriptBuiltin_ReturnZeroForGameDataOperation2824();
        return 2;
    }
    default:
        return ScriptBuiltin_DispatchUnitDataQueries(scriptContext, operationCode);
    }
}
