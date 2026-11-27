#include "types.h"

typedef struct {
    u8 templateId;
    u8 unitType;
    u8 lowerGrowthBound;
    u8 upperGrowthBound;
    u8 pad4[0x3c - 4];
} MenuUnitTemplateBoundsAccess;

typedef struct {
    u8 templateId;
    u8 unitType;
    u8 b2;
    u8 growthAdvanceLimit;
    u8 pad4[0x1c - 4];
} MenuUnitCreationConfigAccess;

extern u8 gMenuConstructedUnit[];
extern MenuUnitTemplateBoundsAccess *ResourceLoad_GetEntryTemplateData(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 EventScript_GetMenuUnitTemplateIndex(void);
extern void Unit_BuildPlacementConfigFromEventTemplate(void *, void *);
extern u8 UnitRoster_CalculateBiasedGrowthAverage(s32);
extern void Unit_InitRecord(void *, void *);
extern void Unit_RerollDuplicateName(void *, s32);
extern void Unit_LearnTemplateAbilities(void *, void *);

void MenuUnitList_InitializeTemplateUnit(void) {
    MenuUnitCreationConfigAccess creationConfig;
    MenuUnitCreationConfigAccess *config;
    MenuUnitTemplateBoundsAccess *templateEntries = ResourceLoad_GetEntryTemplateData();
    MenuUnitTemplateBoundsAccess *templateEntry;
    u8 *constructedUnit = gMenuConstructedUnit;
    config = &creationConfig;
    MI_CpuFill8(config, 0, 0x1c);
    templateEntry = templateEntries + EventScript_GetMenuUnitTemplateIndex();
    Unit_BuildPlacementConfigFromEventTemplate(config, templateEntry);
    config->growthAdvanceLimit = UnitRoster_CalculateBiasedGrowthAverage(0);
    if (config->growthAdvanceLimit < templateEntry->lowerGrowthBound) config->growthAdvanceLimit = templateEntry->lowerGrowthBound;
    if (config->growthAdvanceLimit > templateEntry->upperGrowthBound) config->growthAdvanceLimit = templateEntry->upperGrowthBound;
    Unit_InitRecord(constructedUnit, config);
    Unit_RerollDuplicateName(constructedUnit, 0);
    Unit_LearnTemplateAbilities(constructedUnit, templateEntry);
}
