#include "menu_widget_kinds.h"

typedef struct {
    u32 unit;
    u16 initialAnimationId;
    u8 initialAnimationFlags;
    u8 initialFacing : 4;
    u8 positionOverrideMode : 4;
} MenuWidgetPreviewUnitLoadPayload;
typedef struct {
    u8 type;
    u8 allocationHeapId;
    u8 pad[2];
    MenuWidgetPreviewUnitLoadPayload *payload;
} MenuWidgetPreviewUnitLoadDescriptor;

extern u32 MenuWidget_CollectEntryPreviews(u32 entrySourceKey, MenuWidgetContentPreviewEntry *previewsOut, u32 n);
extern u32 MenuWidget_GetUnitPreviewAnimationId(u32 variant);

#pragma opt_strength_reduction off
u8 MenuWidget_BuildPreviewUnitLoadDescriptors(u32 entrySourceKey, MenuWidgetPreviewUnitLoadDescriptor *descriptors, MenuWidgetPreviewUnitLoadPayload *payloads, u32 descriptorLimit)
{
    MenuWidgetContentPreviewEntry previews[MENU_WIDGET_CONTENT_PREVIEW_COUNT];
    u8 *firstUnitBase;
    s32 previewCount;
    u8 nonzeroUnitCount;
    s32 previewIndex;
    previewCount = MenuWidget_CollectEntryPreviews(entrySourceKey, previews, MENU_WIDGET_CONTENT_PREVIEW_COUNT);
    if (previewCount == 0) {
        return 0;
    }
    nonzeroUnitCount = 0;
    previewIndex = 0;
    firstUnitBase = (u8 *)&previews[0].units[0];
    goto cond;
body:
    if (*(u32 *)(firstUnitBase + previewIndex * sizeof(MenuWidgetContentPreviewEntry)) != 0) {
        if (descriptors != 0 && nonzeroUnitCount < descriptorLimit) {
            MenuWidgetPreviewUnitLoadPayload *payload;
            payloads[nonzeroUnitCount].unit = *(u32 *)(firstUnitBase + previewIndex * sizeof(MenuWidgetContentPreviewEntry));
            payload = &payloads[nonzeroUnitCount];
            payload->initialAnimationId = MenuWidget_GetUnitPreviewAnimationId(((u8 *)&previews[0].animationVariant)[previewIndex * sizeof(MenuWidgetContentPreviewEntry)]);
            payload->initialAnimationFlags = 4;
            payload->initialFacing = 0;
            payload->positionOverrideMode = 1;
            descriptors[nonzeroUnitCount].type = 0xc;
            descriptors[nonzeroUnitCount].allocationHeapId = 0xff;
            descriptors[nonzeroUnitCount].payload = payload;
        }
        nonzeroUnitCount = nonzeroUnitCount + 1;
    }
    previewIndex++;
cond:
    if (previewIndex < previewCount) goto body;
    return nonzeroUnitCount;
}
#pragma opt_strength_reduction reset
