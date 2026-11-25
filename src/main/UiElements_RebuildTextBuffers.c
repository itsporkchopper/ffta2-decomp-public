#include "types.h"

typedef struct {
    u32 f0 : 32;
    u32 f4;
} Dummy;

typedef struct UiTextElementAccess {
    u32 descriptor;
    u32 owner;
    u32 pad : 19;
    u32 kind : 3;
    u32 rest : 10;
    u8 pad2[8];
    u16 f14;
} UiTextElementAccess;

typedef struct UiElementResourceAccess {
    u32 f0;
    UiTextElementAccess **list;
    s32 count;
    u32 resource;
} UiElementResourceAccess;

extern void UiText_RebuildBuffer(UiTextElementAccess *e);

void UiElements_RebuildTextBuffers(UiElementResourceAccess *storage)
{
    UiTextElementAccess *textElement;
    s32 i;

    if (storage == 0 || storage->resource == 0 || storage->list == 0) {
        return;
    }
    i = storage->count - 1;
    goto cond;
body:
    textElement = storage->list[i];
    if (textElement->kind == 3) {
        UiText_RebuildBuffer(textElement);
        textElement->f14 = 0;
    }
    i--;
cond:
    if (i >= 0) goto body;
}
