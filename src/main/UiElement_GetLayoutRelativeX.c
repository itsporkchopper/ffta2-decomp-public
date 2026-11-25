#include "types.h"
typedef struct { u8 pad[4]; s16 f4; u8 pad2[2]; s16 f8; } A;
typedef struct { A *layout; } UiElementLayoutOwnerAccess;
typedef struct { A *descriptor; UiElementLayoutOwnerAccess *owner; } UiElementRelativePositionAccess;
s16 UiElement_GetLayoutRelativeX(UiElementRelativePositionAccess *element)
{
    return element->descriptor->f8 - element->owner->layout->f4;
}
