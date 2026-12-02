#include "types.h"

/* The ARM dispatcher supplies all three operand registers. Individual queries
 * read the operands they need and return the result in r0. */
typedef s32 (*EventScriptValueQuery)(s32, s32, s32);

extern u8 EventScript_QuerySavedByte(u32 variableIndex);
extern u16 EventScript_QuerySavedEventState(void);
extern s32 EventScript_QueryUnitTemplateId(u32 unitSelector);
extern s32 EventScript_QueryUnitDataGroupId(u32 unitSelector);
extern s32 EventScript_QueryUnitCurrentPrimaryResource(u32 unitSelector);
extern u32 EventScript_QueryUnitPrimaryResourcePercentage(u32 unitSelector);
extern s32 EventScript_QueryUnitTurnStartCount(u32 unitSelector);
extern s32 EventScript_QueryUnitInTileRectangle(u32 selector, s32 packedCorner0, s32 packedCorner1);
extern s32 EventScript_QueryBattleChoiceCode(void);
extern s32 EventScript_QueryBattleChoiceSixParameter(void);
extern s32 EventScript_ReadRandomStockItemForText(u32 a);
extern s32 EventScript_ReadReverseIndexedStockItemForText(s32 a);
extern u8 EventScript_QueryLastWindowChoiceIndex(void);
extern s32 EventScript_SetTextArgumentAndReturnValue(s32 primaryArgument);
extern u32 EventScript_QuerySecondarySaveBitEight(void);
extern u32 EventScript_QueryCurrency(void);
extern s32 EventScript_QueryAllocatedMapObjectTileCount(void);
extern s32 EventScript_QueryUnitIsContextUnit(u32 unitSelector);
extern s32 EventScript_QueryUnitPlacementCapacity(s32 placementCapacity);
extern s32 EventScript_QueryAnyUnitInTileRectangle(s32 firstCornerTile, s32 secondCornerTile);
extern s32 EventScript_ReadSavedByteForText(s32 variableIndex);
extern s32 EventScript_QueryUnitAiProgramIndex(u32 unitSelector);
extern s32 EventScript_GetCalendarMonth(void);
extern u32 EventScript_GetFirstSceneLoadParameterByte(void);
extern s32 EventScript_QueryFiveChoiceIndexIfAbsent(void);
extern s32 EventScript_QueryItemIdIfOwned(s32 itemId);
extern s32 EventScript_QueryPartyMenuRosterCopyComplete(void);
extern s32 EventScript_QuerySavedEntryState(u32 entryId);
extern s32 EventScript_QueryCurrentMidiId(void);
extern s32 EventScript_QueryRosterLearnedAbility(s32 abilityId);
extern s32 EventScript_HasRecordedUnitAssociation(u32 assignedSelector);
extern s32 EventScript_QueryRecordedUnitAssociationSelectorMatch(u32 selector, u32 expectedSelector);
extern s32 EventScript_QueryRecordedUnitAssociationFlag(u32 selector, u32 flagIndex);
extern s32 EventScript_HasModeSevenUnitListEntries(void);
extern s32 EventScript_ReadSavedByteSelectedStockItemForText(void);
extern s32 EventScript_IsSegmentedTextPanelExitRequested(void);

const EventScriptValueQuery gEventScriptValueQueries[] = {
    (EventScriptValueQuery)EventScript_QuerySavedByte,
    (EventScriptValueQuery)EventScript_QuerySavedEventState,
    (EventScriptValueQuery)EventScript_QueryUnitTemplateId,
    (EventScriptValueQuery)EventScript_QueryUnitDataGroupId,
    (EventScriptValueQuery)EventScript_QueryUnitCurrentPrimaryResource,
    (EventScriptValueQuery)EventScript_QueryUnitPrimaryResourcePercentage,
    (EventScriptValueQuery)EventScript_QueryUnitTurnStartCount,
    (EventScriptValueQuery)EventScript_QueryUnitInTileRectangle,
    (EventScriptValueQuery)EventScript_QueryBattleChoiceCode,
    (EventScriptValueQuery)EventScript_QueryBattleChoiceSixParameter,
    (EventScriptValueQuery)EventScript_ReadRandomStockItemForText,
    (EventScriptValueQuery)EventScript_ReadReverseIndexedStockItemForText,
    (EventScriptValueQuery)EventScript_QueryLastWindowChoiceIndex,
    (EventScriptValueQuery)EventScript_SetTextArgumentAndReturnValue,
    (EventScriptValueQuery)EventScript_QuerySecondarySaveBitEight,
    (EventScriptValueQuery)EventScript_QueryCurrency,
    (EventScriptValueQuery)EventScript_QueryAllocatedMapObjectTileCount,
    (EventScriptValueQuery)EventScript_QueryUnitIsContextUnit,
    (EventScriptValueQuery)EventScript_QueryUnitPlacementCapacity,
    (EventScriptValueQuery)EventScript_QueryAnyUnitInTileRectangle,
    (EventScriptValueQuery)EventScript_ReadSavedByteForText,
    (EventScriptValueQuery)EventScript_QueryUnitAiProgramIndex,
    (EventScriptValueQuery)EventScript_GetCalendarMonth,
    (EventScriptValueQuery)EventScript_GetFirstSceneLoadParameterByte,
    (EventScriptValueQuery)EventScript_QueryFiveChoiceIndexIfAbsent,
    (EventScriptValueQuery)EventScript_QueryItemIdIfOwned,
    (EventScriptValueQuery)EventScript_QueryPartyMenuRosterCopyComplete,
    (EventScriptValueQuery)EventScript_QuerySavedEntryState,
    (EventScriptValueQuery)EventScript_QueryCurrentMidiId,
    (EventScriptValueQuery)EventScript_QueryRosterLearnedAbility,
    (EventScriptValueQuery)EventScript_HasRecordedUnitAssociation,
    (EventScriptValueQuery)EventScript_QueryRecordedUnitAssociationSelectorMatch,
    (EventScriptValueQuery)EventScript_QueryRecordedUnitAssociationFlag,
    (EventScriptValueQuery)EventScript_HasModeSevenUnitListEntries,
    (EventScriptValueQuery)EventScript_ReadSavedByteSelectedStockItemForText,
    (EventScriptValueQuery)EventScript_IsSegmentedTextPanelExitRequested,
};

typedef char EventScriptValueQueriesSizeCheck[(sizeof(gEventScriptValueQueries) == 0x90) ? 1 : -1];

s32 EventScript_DispatchValueQuery(s32 queryIndex, s32 firstArgument, s32 secondArgument, s32 thirdArgument)
{
    s32 i;
    if (queryIndex < 0) i = 0;
    else {
        i = queryIndex;
        if (i > 0x23) i = 0x23;
    }
    return gEventScriptValueQueries[i](firstArgument, secondArgument, thirdArgument);
}
