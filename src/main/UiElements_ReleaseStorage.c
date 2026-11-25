#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 lo : 19;
    u32 kind : 3;
} UiElementKindAccess;

typedef struct {
    u32 f0;
    UiElementKindAccess **elements;
    u32 elementCount;
} UiElementStorageAccess;

extern void UiText_ReleaseElementData(UiElementKindAccess *e);
extern void Mem_Free(void *p);

void UiElements_ReleaseStorage(UiElementStorageAccess *storage)
{
    UiElementKindAccess **elementCursor;
    u32 i;

    if (storage == 0 || (elementCursor = storage->elements) == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    switch (elementCursor[0]->kind) {
    case 3:
        UiText_ReleaseElementData(elementCursor[0]);
        break;
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    }
    i++;
    elementCursor++;
cond:
    if (i < storage->elementCount) goto body;
    Mem_Free(storage->elements);
    storage->elements = 0;
}
