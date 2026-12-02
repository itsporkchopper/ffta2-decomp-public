#include "battle_slot.h"
#include "battle_context.h"

typedef struct {
    u8 templateId, unitType, b2, growthStage;
    u8 pad4[0xa];
    u16 unitFlags;
    u8 pad10[0xc];
    u8 tileX, tileY, direction, creationMode;
    u8 pad20[4];
} EventTemplatePlacementConfigView;
typedef struct {
    u8 pad0[2];
    u8 minimumGrowthStage;
    u8 maximumGrowthStage;
    u8 pad4[0x1a - 4];
    u8 b1a;
    u8 pad1b[0x3a - 0x1b];
    u8 setsUnitFlag0x2 : 1;
    u8 useCreationMode2 : 1;
    u8 pad3b[0x3c - 0x3b];
} EventUnitCreationTemplateView;

extern EventUnitCreationTemplateView *ResourceLoad_GetEntryTemplateData(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void Unit_BuildPlacementConfigFromEventTemplate(EventTemplatePlacementConfigView *placementConfigOut, EventUnitCreationTemplateView *eventTemplate);
extern s32 UnitData_GetProperty(s32 templateId, s32 unitType, s32 propertyId);
extern u32 UnitRoster_CalculateBiasedGrowthAverage(u32 growthBiasFlags);
extern u32 Unit_AdjustGeneratedGrowthStage(u32 growthStage, u32 growthAdjustmentFlags);
extern s32 Unit_FindOrCreateAndPlaceFromConfig(EventTemplatePlacementConfigView *placementConfig);
extern void Unit_LearnTemplateAbilities(s32 unit, EventUnitCreationTemplateView *eventTemplate);
extern void Unit_ApplyEventTemplateBattleState(s32 unit, EventUnitCreationTemplateView *eventTemplate, s32 eventTemplateIndex);
extern u8 *Unit_GetProperty(s32 unit, s32 propertyId);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *actorManager, s32 unit);
extern void UnitActor_SetAlphaByUnit(s32 unit, s32 alpha);
extern s32 UnitRoster_CreateUnit(EventTemplatePlacementConfigView *unitConfig);

static inline BOOL chk(s32 unit, u32 unitFlagMask)
{
    return ((u32)Unit_GetProperty(unit, 8) & unitFlagMask) != 0;
}

s32 Unit_FindOrCreateFromEventTemplate(s32 eventTemplateIndex, u32 creationFlags, u32 tileX, u32 tileY, u8 direction)
{
    EventUnitCreationTemplateView *eventTemplates;
    EventUnitCreationTemplateView *eventTemplate;
    EventTemplatePlacementConfigView placementConfig;
    EventTemplatePlacementConfigView *placementConfigPtr;
    s32 clearActorAlpha;
    s32 skipDefaultActorCreation;
    s32 unit;
    u32 h;
    BattleSlot *battleSlot;
#ifdef BUGFIX
    u32 recordClearedActorAlpha;
#endif

    eventTemplates = ResourceLoad_GetEntryTemplateData();
    clearActorAlpha = 0;
    if (eventTemplates == 0) {
        return clearActorAlpha;
    }
    eventTemplate = eventTemplates + eventTemplateIndex;
    if ((creationFlags & 0xc0) != 0) {
        clearActorAlpha = 1;
    }
#ifdef BUGFIX
    recordClearedActorAlpha = creationFlags & 0x40;
#endif
    creationFlags &= 0x3f;
    MI_CpuFill8(&placementConfig, 0, 0x24);
    placementConfigPtr = &placementConfig;
    Unit_BuildPlacementConfigFromEventTemplate(placementConfigPtr, eventTemplate);
    if (creationFlags == 0) {
    placementConfig.tileX = tileX;
    placementConfig.tileY = tileY;
    placementConfig.direction = direction;
    placementConfig.creationMode = eventTemplate->useCreationMode2 ? 2 : 1;
    if (UnitData_GetProperty(0, placementConfigPtr->unitType, 0x8c) != 0) {
        placementConfig.creationMode = 4;
    }
    placementConfigPtr->unitFlags = eventTemplate->setsUnitFlag0x2 ? 2 : 0;
    switch (placementConfig.creationMode) {
    case 1:
        placementConfigPtr->unitFlags |= 1;
        break;
    case 2:
        placementConfigPtr->unitFlags |= 4;
        break;
    case 4:
        placementConfigPtr->unitFlags |= 0x20;
        break;
    }
    placementConfigPtr->growthStage = UnitRoster_CalculateBiasedGrowthAverage(placementConfigPtr->unitFlags);
    if (placementConfigPtr->growthStage < eventTemplate->minimumGrowthStage) placementConfigPtr->growthStage = eventTemplate->minimumGrowthStage;
    if (placementConfigPtr->growthStage > eventTemplate->maximumGrowthStage) placementConfigPtr->growthStage = eventTemplate->maximumGrowthStage;
    if (eventTemplate->minimumGrowthStage != eventTemplate->maximumGrowthStage) {
        placementConfigPtr->growthStage = Unit_AdjustGeneratedGrowthStage(placementConfigPtr->growthStage, placementConfigPtr->unitFlags);
    }
    unit = Unit_FindOrCreateAndPlaceFromConfig(&placementConfig);
    Unit_LearnTemplateAbilities(unit, eventTemplate);
    Unit_ApplyEventTemplateBattleState(unit, eventTemplate, eventTemplateIndex);
    skipDefaultActorCreation = 0;
    if (chk(unit, 0x20)) {
        if (chk(unit, 0x80)) {
            skipDefaultActorCreation = 1;
        }
    }
    if (skipDefaultActorCreation == 0) {
        UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
    }
    if (clearActorAlpha != 0) {
        UnitActor_SetAlphaByUnit(unit, 0);
        battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
#ifdef BUGFIX
        if (recordClearedActorAlpha != 0 && battleSlot != 0) {
            battleSlot->visibilityFlags |= 1;
        }
#else
        //! @bug creationFlags is already masked to 0x3f, so this test is always false and the slot never records the alpha-0 actor.
        if ((creationFlags & 0x40) != 0 && battleSlot != 0) {
            battleSlot->visibilityFlags |= 1;
        }
#endif
    }
    } else {
        placementConfigPtr->growthStage = UnitRoster_CalculateBiasedGrowthAverage(0);
        if (placementConfigPtr->growthStage < eventTemplate->minimumGrowthStage) placementConfigPtr->growthStage = eventTemplate->minimumGrowthStage;
        if (placementConfigPtr->growthStage > eventTemplate->maximumGrowthStage) placementConfigPtr->growthStage = eventTemplate->maximumGrowthStage;
        unit = UnitRoster_CreateUnit(placementConfigPtr);
        Unit_LearnTemplateAbilities(unit, eventTemplate);
    }
    return unit;
}
