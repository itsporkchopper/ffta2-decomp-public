#include "types.h"

typedef struct {
    u8 templateId, unitType, f2, f3, f4, f5, f6, f7;
    u16 nameMessageId, fa, fc, flags;
} UnitInitConfigView;

typedef struct {
    u8 p0[5];
    u8 templateId, unitType, f7, p8[2];
    u16 flags, nameMessageAndFlag;
    u8 fe, ff;
    u16 f10, f12;
    u8 p14[7];
    u8 f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
} UnitInitRecordView;

typedef struct {
    u8 p0[0x10];
    u16 nameMessageId;
    u8 unitType;
    u8 p13;
    u16 f14, f16;
} UnitTemplateInitView;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern UnitTemplateInitView *UnitTemplate_GetData(void);
extern u32 Unit_GetDataProperty(UnitInitRecordView *u, u32 n);
extern u32 Unit_GetProperty(UnitInitRecordView *u, u32 n);
extern s32 Unit_AdvanceGrowthStage(UnitInitRecordView *u);
extern u16 Unit_GenerateNameMessageId(UnitInitRecordView *u);
extern void Unit_CopyConfigurationLoadout(UnitInitRecordView *u, UnitInitConfigView *s);

static inline BOOL tst(UnitInitRecordView *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x40) != 0;
}

UnitInitRecordView *Unit_InitRecord(UnitInitRecordView *unit, UnitInitConfigView *config)
{
    UnitTemplateInitView *templateData;
    u32 preserveRecordFlag;
    s32 i;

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
        unit->f10 = Unit_GetDataProperty(unit, 0x4d);
        unit->f12 = Unit_GetDataProperty(unit, 0x4e);
        if (templateData->f14 != 0) unit->f10 = templateData->f14;
        if (templateData->f16 != 0) unit->f12 = templateData->f16;
    } else {
        unit->unitType = config->unitType;
        unit->nameMessageAndFlag = Unit_GenerateNameMessageId(unit);
        unit->f10 = Unit_GetDataProperty(unit, 0x4d);
        unit->f12 = Unit_GetDataProperty(unit, 0x4e);
    }
    if (config->nameMessageId != 0) unit->nameMessageAndFlag = config->nameMessageId | 0x8000;
    if (config->fa != 0) unit->f10 = config->fa;
    if (config->fc != 0) unit->f12 = config->fc;
    if (Unit_GetDataProperty(unit, 0x8d) != 0) unit->flags |= 0x80;
    unit->fe = Unit_GetDataProperty(unit, 0x7a);
    unit->ff = config->f2;
    if (tst(unit)) return unit;
    unit->f7 = Unit_GetDataProperty(unit, 0x5a);
    if (preserveRecordFlag == 0) unit->f1c = 0x32;
    i = 0;
    goto cond;
body:
    if (Unit_AdvanceGrowthStage(unit) == 0) goto done;
    i++;
cond:
    if (i < config->f3) goto body;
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
