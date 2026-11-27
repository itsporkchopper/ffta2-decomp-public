#include "types.h"

typedef struct {
    u8 templateId, unitType, secondaryAbilityGroupId, growthAdvanceCount, f4, f5, f6, f7;
    u16 nameMessageId, labelMessageIdOverride, helpContentKeyOverride, flags;
} UnitInitConfigView;

typedef struct {
    u8 p0[5];
    u8 templateId, unitType, unitDataGroupId, p8[2];
    u16 flags, nameMessageAndFlag;
    u8 primaryAbilityGroupId, secondaryAbilityGroupId;
    u16 labelMessageId, helpContentKey;
    u8 p14[7];
    u8 f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
} UnitInitRecordView;

typedef struct {
    u8 p0[0x10];
    u16 nameMessageId;
    u8 unitType;
    u8 p13;
    u16 labelMessageIdOverride, helpContentKeyOverride;
} UnitTemplateInitView;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern UnitTemplateInitView *UnitTemplate_GetData(void);
extern u32 Unit_GetDataProperty(UnitInitRecordView *unit, u32 propertyId);
extern u32 Unit_GetProperty(UnitInitRecordView *unit, u32 propertyId);
extern s32 Unit_AdvanceGrowthStage(UnitInitRecordView *unit);
extern u16 Unit_GenerateNameMessageId(UnitInitRecordView *unit);
extern void Unit_CopyConfigurationLoadout(UnitInitRecordView *unit, UnitInitConfigView *config);

static inline BOOL tst(UnitInitRecordView *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x40) != 0;
}

UnitInitRecordView *Unit_InitRecord(UnitInitRecordView *unit, UnitInitConfigView *config)
{
    UnitTemplateInitView *templateData;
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
        templateData = UnitTemplate_GetData();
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
    unit->unitDataGroupId = Unit_GetDataProperty(unit, 0x5a);
    if (preserveRecordFlag == 0) unit->f1c = 0x32;
    growthAdvanceIndex = 0;
    goto cond;
body:
    if (Unit_AdvanceGrowthStage(unit) == 0) goto done;
    growthAdvanceIndex++;
cond:
    if (growthAdvanceIndex < config->growthAdvanceCount) goto body;
done:
    Unit_CopyConfigurationLoadout(unit, config);
    unit->f1d = 1;
    unit->f1e = Unit_GetDataProperty(unit, 0x6d);
    unit->f1f = Unit_GetDataProperty(unit, 0x6e);
    unit->f20 = Unit_GetDataProperty(unit, 0x6f);
    unit->f21 = Unit_GetDataProperty(unit, 0x70);
    unit->f22 = Unit_GetDataProperty(unit, 0x71);
    unit->f23 = Unit_GetDataProperty(unit, 0x72);
    unit->f24 = Unit_GetDataProperty(unit, 0x73);
    unit->f25 = Unit_GetDataProperty(unit, 0x74);
    return unit;
}
