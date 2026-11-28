#include "types.h"

typedef struct UiObjectHitTestControlPrefixView {
    u8 pad[0xc4];
    u32 pad0 : 4;
    u32 hitTestEnabled : 1;
    u32 rest : 27;
} UiObjectHitTestControlPrefixView;

extern void UiObj_SetHitRectsEnabled(UiObjectHitTestControlPrefixView *object, u8 enabled);

void UiObj_SetHitTestEnabled(UiObjectHitTestControlPrefixView *object, u8 enabled)
{
    if (object != 0) {
        object->hitTestEnabled = enabled;
    }
    UiObj_SetHitRectsEnabled(object, enabled);
}
