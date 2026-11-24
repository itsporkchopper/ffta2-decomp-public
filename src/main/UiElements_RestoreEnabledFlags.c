#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
} UiElementEnableDescriptor;

typedef struct {
    UiElementEnableDescriptor *descriptor;
    u8 pad4[4];
    u32 lo : 22;
    u32 enabled : 1;
    u32 hi : 9;
} UiElementEnableAccess;

typedef struct {
    u32 f0;
    UiElementEnableAccess **elements;
    s32 elementCount;
    u8 padc[0x10];
    u32 lo : 4;
    u32 mid : 8;
    u32 hi : 20;
} UiElementStorageAccess;

void UiElements_RestoreEnabledFlags(UiElementStorageAccess *storage)
{
    s32 i;
    storage->mid = 0;
    i = storage->elementCount - 1;
    goto cond;
body:
    {
        UiElementEnableAccess *element = storage->elements[i];
        i--;
        element->enabled = element->descriptor->b6;
    }
cond:
    if (i >= 0) goto body;
}
