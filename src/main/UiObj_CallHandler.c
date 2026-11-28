#include "types.h"

typedef struct UiObjectMessageHandlerPrefixView {
    s32 (*messageHandler)(struct UiObjectMessageHandlerPrefixView *o, void *v);
} UiObjectMessageHandlerPrefixView;

s32 UiObj_CallHandler(UiObjectMessageHandlerPrefixView *object, void *message)
{
    if (object->messageHandler == 0) {
        return 0;
    }
    return object->messageHandler(object, message);
}
