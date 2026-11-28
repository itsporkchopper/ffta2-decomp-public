#include "types.h"

typedef struct { u8 pad[0x10]; u16 abilityId; u8 pad2[6]; u8 rangeEstimate; u8 f19; u8 f1a; u8 pad3; } AiDistanceAbilityRecordView;
typedef struct { u8 pad[6]; s16 abilityCount; AiDistanceAbilityRecordView abilityRecords[1]; } AiDistanceAbilityListPrefixView;
typedef struct { u8 pad[4]; u8 sourceTileX; u8 sourceTileY; u8 pad2[0x78]; u16 programIndex; } AiDistanceContextPrefixView;
extern void UnitList_BuildFilteredSortedBattleUnits(AiDistanceContextPrefixView *, s32, s32);
extern void *UnitList_GetFilteredBattleUnitAtIndex(AiDistanceContextPrefixView *, s32);
extern AiDistanceAbilityListPrefixView *Battle_GetCurrentAiAbilityList(AiDistanceContextPrefixView *);
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Ability_PassesAiFilterModeOne(u32);
extern s32 Ability_PassesAiFilterModeFour(u32);
extern s32 Ability_PassesAiFilterModeThree(u32);
extern s32 abs(s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Battle_MarkDistantRedundantAiAbilities(AiDistanceContextPrefixView *aiContext)
{
    AiDistanceAbilityRecordView *abilityRecord;
    s32 abilityIndex;
    s32 modeThreeAbilityCount;
    s32 modeOneOrFourAbilityCount;
    AiDistanceAbilityListPrefixView *abilityList;
    void *firstFilterUnit;
    void *secondFilterUnit;
    s32 firstFilterTileX, firstFilterTileY, secondFilterTileX, secondFilterTileY;
    if (aiContext->programIndex != 0xff) return;
    UnitList_BuildFilteredSortedBattleUnits(aiContext, 1, 0);
    firstFilterUnit = UnitList_GetFilteredBattleUnitAtIndex(aiContext, 0);
    UnitList_BuildFilteredSortedBattleUnits(aiContext, 2, 0);
    secondFilterUnit = UnitList_GetFilteredBattleUnitAtIndex(aiContext, 0);
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    modeThreeAbilityCount = 0;
    modeOneOrFourAbilityCount = 0;
    if (firstFilterUnit != 0) {
        firstFilterTileX = Unit_GetBattleSlotProperty(firstFilterUnit, 0x2e) & 0xff;
        firstFilterTileY = Unit_GetBattleSlotProperty(firstFilterUnit, 0x2f) & 0xff;
    }
    if (secondFilterUnit != 0) {
        secondFilterTileX = Unit_GetBattleSlotProperty(secondFilterUnit, 0x2e) & 0xff;
        secondFilterTileY = Unit_GetBattleSlotProperty(secondFilterUnit, 0x2f) & 0xff;
    }
    abilityIndex = 0;
    goto c1;
b1:
    {
        abilityRecord = &abilityList->abilityRecords[abilityIndex];
        if (abilityRecord->abilityId == 0x31f) goto n1;
        if (Ability_PassesAiFilterModeOne(abilityRecord->abilityId) != 0 || Ability_PassesAiFilterModeFour(abilityRecord->abilityId) != 0) {
            modeOneOrFourAbilityCount++;
        } else if (Ability_PassesAiFilterModeThree(abilityRecord->abilityId) != 0) {
            modeThreeAbilityCount++;
        }
    }
n1:
    abilityIndex++;
c1:
    if (abilityIndex < abilityList->abilityCount) goto b1;
    abilityIndex = 0;
    goto c2;
b2:
    {
        abilityRecord = &abilityList->abilityRecords[abilityIndex];
        if (abilityRecord->abilityId == 0x31f) goto n2;
        if (Ability_PassesAiFilterModeOne(abilityRecord->abilityId) != 0 || Ability_PassesAiFilterModeFour(abilityRecord->abilityId) != 0) {
            if (secondFilterUnit != 0 && modeOneOrFourAbilityCount > 1) {
                if (abs(secondFilterTileX - aiContext->sourceTileX) + abs(secondFilterTileY - aiContext->sourceTileY) > abilityRecord->rangeEstimate) {
                    abilityRecord->f19 = 1;
                    abilityRecord->f1a = 1;
                    modeOneOrFourAbilityCount--;
                }
            }
        } else if (Ability_PassesAiFilterModeThree(abilityRecord->abilityId) != 0 && firstFilterUnit != 0) {
            if (modeThreeAbilityCount > 1) {
                if (abs(firstFilterTileX - aiContext->sourceTileX) + abs(firstFilterTileY - aiContext->sourceTileY) > abilityRecord->rangeEstimate) {
                    abilityRecord->f19 = 1;
                    abilityRecord->f1a = 1;
                    modeOneOrFourAbilityCount--;
                }
            }
        }
    }
n2:
    abilityIndex++;
c2:
    if (abilityIndex < abilityList->abilityCount) goto b2;
}
