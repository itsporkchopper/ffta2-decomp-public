#include "types.h"
extern void UiElement_SetDrawCallback(void *, u32, u32, u32);
typedef struct { u8 pad[0x10]; u8 associatedMatchCount; } UiCallbackCountDescriptorAccess;
typedef struct { UiCallbackCountDescriptorAccess *descriptor; u8 pad[0x19]; u8 associatedMatchCount; } UiCallbackInitAccess;
void UiElement_InitCallbackData(UiCallbackInitAccess *element)
{
    element->associatedMatchCount = element->descriptor->associatedMatchCount;
    UiElement_SetDrawCallback(element, 0, 0, 0);
}
