#include "types.h"

typedef struct {
    u8 pad[0x2c];
    s32 elementCount;
    u8 pad2[0x70 - 0x30];
    s32 renderDepthBase;
} UiObjectNominalZPrefixView;

s32 UiObj_GetNominalPostElementZBase(UiObjectNominalZPrefixView *object)
{
    if (object == 0) {
        return 0;
    }
    return -(object->renderDepthBase - (object->elementCount + 1) * 100);
}
