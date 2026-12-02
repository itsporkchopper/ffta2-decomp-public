#include "types.h"

typedef struct {
    u8 pad0;
    u8 unitType;
    u8 pad2[0x3a - 2];
    u8 p0 : 1;
    u8 f1 : 1;
    u8 skipBattlePlacement : 1;
    u8 pad3b[0x3c - 0x3b];
} EventUnitCreationTemplateView;

extern EventUnitCreationTemplateView *ResourceLoad_GetEntryTemplateData(void);
extern s32 EventScript_GetEntryDataHeaderValue(s32 headerValueSelector);
extern s32 EventScript_IsUnitTypeExcludedFromRandomPlacement(s32 unitType);
extern u32 Rand_NextU32(s32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 EventScript_ResolvePlacementTemplateIndex(u32 templateSelector)
{
    EventUnitCreationTemplateView *entryTemplateData;
    s32 templateCount;
    s32 i;
    s32 eligibleIndex;
    u32 cnt;
    EventUnitCreationTemplateView *eventTemplate;

    entryTemplateData = ResourceLoad_GetEntryTemplateData();
    templateCount = EventScript_GetEntryDataHeaderValue(2);
    if (templateSelector == 0x7f) goto c7f;
    if (templateSelector != 0x80) goto end;
    if (entryTemplateData == 0) { templateSelector = 0xff; goto end; }
    templateSelector = 0xff;
    cnt = 0;
    i = 0;
    goto cond1;
body1:
    eventTemplate = entryTemplateData + i;
    if (eventTemplate->f1 == 0) {
        if (EventScript_IsUnitTypeExcludedFromRandomPlacement(eventTemplate->unitType) == 0) {
            cnt++;
        }
    }
    i++;
cond1:
    if (i < templateCount) goto body1;
    cnt = Rand_NextU32(0) % cnt;
    eligibleIndex = 0;
    i = 0;
    goto cond2;
body2:
    eventTemplate = entryTemplateData + i;
    if (eventTemplate->f1 == 0) {
        if (EventScript_IsUnitTypeExcludedFromRandomPlacement(eventTemplate->unitType) == 0) {
            if (eligibleIndex == cnt) {
                templateSelector = (u8)i;
                goto end;
            }
            eligibleIndex++;
        }
    }
    i++;
cond2:
    if (i < templateCount) goto body2;
    templateSelector = templateSelector;
    goto end;
c7f:
    if (entryTemplateData == 0) { templateSelector = 0xff; goto end; }
    templateSelector = 0xff;
    cnt = 0;
    i = 0;
    goto cond3;
body3:
    eventTemplate = entryTemplateData + i;
    if (eventTemplate->skipBattlePlacement != 0) {
        if (eventTemplate->f1 == 0) {
            if (EventScript_IsUnitTypeExcludedFromRandomPlacement(eventTemplate->unitType) == 0) {
                cnt++;
            }
        }
    }
    i++;
cond3:
    if (i < templateCount) goto body3;
    cnt = Rand_NextU32(0) % cnt;
    eligibleIndex = 0;
    i = 0;
    goto cond4;
body4:
    eventTemplate = entryTemplateData + i;
    if (eventTemplate->skipBattlePlacement != 0) {
        if (eventTemplate->f1 == 0) {
            if (EventScript_IsUnitTypeExcludedFromRandomPlacement(eventTemplate->unitType) == 0) {
                if (eligibleIndex == cnt) {
                    templateSelector = (u8)i;
                    goto end;
                }
                eligibleIndex++;
            }
        }
    }
    i++;
cond4:
    if (i < templateCount) goto body4;
end:
    return templateSelector;
}
