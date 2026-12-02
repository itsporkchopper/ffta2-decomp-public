#include "unit_data.h"
#include "unit.h"

typedef struct {
    u8 templateId, unitType, secondaryAbilityGroupId, growthAdvanceCount, f4, f5, f6, f7;
    u16 nameMessageId, labelMessageIdOverride, helpContentKeyOverride, flags;
} UnitInitConfigView;



extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Unit_GetDataProperty(Unit *unit, u32 propertyId);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern s32 Unit_AdvanceGrowthStage(Unit *unit);
extern u16 Unit_GenerateNameMessageId(Unit *unit);
extern void Unit_CopyConfigurationLoadout(Unit *unit, UnitInitConfigView *config);

static inline BOOL tst(Unit *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x40) != 0;
}

Unit *Unit_InitRecord(Unit *unit, UnitInitConfigView *config)
{
    UnitTemplateData *templateData;
    u32 preserveRecordFlag;
    s32 growthAdvanceIndex;

    if (unit == 0 || config == 0) return 0;

    preserveRecordFlag = config->flags & 0x8000;
    if (preserveRecordFlag == 0) {
        if (config->flags & 0x40) {
            MI_CpuFill8(unit, 0, 0x14);
        } else {
            MI_CpuFill8(unit, 0, 0x11c);
        }
    }
    config->flags &= ~0x8000;
    unit->templateId = config->templateId;
    unit->flags = config->flags;
    if (unit->templateId != 0) {
        templateData = UnitTemplate_GetData(unit->templateId);
        unit->unitType = templateData->unitType;
        if (config->unitType != 0) unit->unitType = config->unitType;
        unit->nameMessageAndFlag = templateData->nameMessageId | 0x8000;
        unit->labelMessageId = Unit_GetDataProperty(unit, 0x4d);
        unit->helpContentKey = Unit_GetDataProperty(unit, 0x4e);
        if (templateData->labelMessageIdOverride != 0) unit->labelMessageId = templateData->labelMessageIdOverride;
        if (templateData->helpContentKeyOverride != 0) unit->helpContentKey = templateData->helpContentKeyOverride;
    } else {
        unit->unitType = config->unitType;
        unit->nameMessageAndFlag = Unit_GenerateNameMessageId(unit);
        unit->labelMessageId = Unit_GetDataProperty(unit, 0x4d);
        unit->helpContentKey = Unit_GetDataProperty(unit, 0x4e);
    }
    if (config->nameMessageId != 0) unit->nameMessageAndFlag = config->nameMessageId | 0x8000;
    if (config->labelMessageIdOverride != 0) unit->labelMessageId = config->labelMessageIdOverride;
    if (config->helpContentKeyOverride != 0) unit->helpContentKey = config->helpContentKeyOverride;
    if (Unit_GetDataProperty(unit, 0x8d) != 0) unit->flags |= 0x80;
    unit->primaryAbilityGroupId = Unit_GetDataProperty(unit, 0x7a);
    unit->secondaryAbilityGroupId = config->secondaryAbilityGroupId;
    if (tst(unit)) return unit;
    unit->race = Unit_GetDataProperty(unit, 0x5a);
    if (preserveRecordFlag == 0) unit->readinessIncrement = 0x32;
    growthAdvanceIndex = 0;
    goto cond;
body:
    if (Unit_AdvanceGrowthStage(unit) == 0) goto done;
    growthAdvanceIndex++;
cond:
    if (growthAdvanceIndex < config->growthAdvanceCount) goto body;
done:
    Unit_CopyConfigurationLoadout(unit, config);
    unit->elementAffinity[0] = 1;
    unit->elementAffinity[1] = Unit_GetDataProperty(unit, 0x6d);
    unit->elementAffinity[2] = Unit_GetDataProperty(unit, 0x6e);
    unit->elementAffinity[3] = Unit_GetDataProperty(unit, 0x6f);
    unit->elementAffinity[4] = Unit_GetDataProperty(unit, 0x70);
    unit->elementAffinity[5] = Unit_GetDataProperty(unit, 0x71);
    unit->elementAffinity[6] = Unit_GetDataProperty(unit, 0x72);
    unit->elementAffinity[7] = Unit_GetDataProperty(unit, 0x73);
    unit->elementAffinity[8] = Unit_GetDataProperty(unit, 0x74);
    return unit;
}
