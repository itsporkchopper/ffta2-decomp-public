#include "types.h"

typedef struct {
    u8 pad[5];
    u8 b5;
    u8 pad2[2];
    u32 firstUnit;
    u8 pad3[0x14];
} MenuWidgetEntryPreviewUnitAccess;
typedef struct {
    u32 unit;
    u16 h4;
    u8 b6;
    u8 lo : 4;
    u8 hi : 4;
} MenuWidgetPreviewUnitLoadPayload;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[2];
    MenuWidgetPreviewUnitLoadPayload *payload;
} MenuWidgetPreviewUnitLoadDescriptor;

extern u32 MenuWidget_CollectEntryPreviews(u32 a, MenuWidgetEntryPreviewUnitAccess *buf, u32 n);
extern u32 MenuWidget_GetUnitPreviewAnimationId(u32 v);

#pragma opt_strength_reduction off
u8 MenuWidget_BuildPreviewUnitLoadDescriptors(u32 entrySourceKey, MenuWidgetPreviewUnitLoadDescriptor *descriptors, MenuWidgetPreviewUnitLoadPayload *payloads, u32 descriptorLimit)
{
    MenuWidgetEntryPreviewUnitAccess previews[4];
    u8 *firstUnitBase;
    s32 previewCount;
    u8 nonzeroUnitCount;
    s32 previewIndex;
    previewCount = MenuWidget_CollectEntryPreviews(entrySourceKey, previews, 4);
    if (previewCount == 0) {
        return 0;
    }
    nonzeroUnitCount = 0;
    previewIndex = 0;
    firstUnitBase = (u8 *)&previews[0].firstUnit;
    goto cond;
body:
    if (*(u32 *)(firstUnitBase + previewIndex * 32) != 0) {
        if (descriptors != 0 && nonzeroUnitCount < descriptorLimit) {
            MenuWidgetPreviewUnitLoadPayload *payload;
            payloads[nonzeroUnitCount].unit = *(u32 *)(firstUnitBase + previewIndex * 32);
            payload = &payloads[nonzeroUnitCount];
            payload->h4 = MenuWidget_GetUnitPreviewAnimationId(((u8 *)&previews[0].b5)[previewIndex * 32]);
            payload->b6 = 4;
            payload->lo = 0;
            payload->hi = 1;
            descriptors[nonzeroUnitCount].b0 = 0xc;
            descriptors[nonzeroUnitCount].b1 = 0xff;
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
