#include "types.h"

typedef struct {
    u8 pad[0x64];
    s32 xyScale;
} UiObjectScaleAccess;

void UiObj_SetXYScaleF32(UiObjectScaleAccess *object, float scale)
{
    float conversionValue;

    if (object == 0) {
        return;
    }
    if (scale > 0.0f) {
        conversionValue = 0.5f + 4096.0f * scale;
    } else {
        conversionValue = 4096.0f * scale - 0.5f;
    }
    object->xyScale = (s32)conversionValue;
}
