#include "types.h"
typedef struct { u32 objects[28]; u32 orderedObjects[28]; u32 objectCount; } UiObjectRegistryAccess;
extern UiObjectRegistryAccess gUiObjectRegistry;
void UiObj_RemoveFromRegistry(u32 objectAddress)
{
    s32 i = 0; UiObjectRegistryAccess *registry = &gUiObjectRegistry; s32 z1 = 0; s32 z2 = 0;
    goto cond;
body:
    if (registry->objects[i] != 0 && objectAddress == registry->objects[i]) {
        registry->objects[i] = z1;
        registry->objectCount--;
    }
    if (registry->orderedObjects[i] != 0 && objectAddress == registry->orderedObjects[i]) {
        registry->orderedObjects[i] = z2;
    }
    i++;
cond:
    if (i < 0x1c) goto body;
}
