#include "types.h"

typedef struct UiObjectHitRectsPrefixView {
    u8 pad[0x8c];
    void *hitRectStorage;
} UiObjectHitRectsPrefixView;

extern void HitRects_SetEnabled(void *hitRects, u32 enabled);

void UiObj_SetHitRectsEnabled(UiObjectHitRectsPrefixView *object, u32 enabled)
{
    if (object == 0 || object->hitRectStorage == 0) {
        return;
    }
    HitRects_SetEnabled(object->hitRectStorage, (u8)enabled);
}
