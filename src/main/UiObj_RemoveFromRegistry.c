#include "types.h"
typedef struct { u32 registeredObjects[28]; u32 orderedObjects[28]; u32 objectCount; } UiObjectRegistryAccess;
extern UiObjectRegistryAccess gUiObjectRegistry;
void UiObj_RemoveFromRegistry(u32 objectAddress)
{
    s32 registryIndex = 0; UiObjectRegistryAccess *registry = &gUiObjectRegistry; s32 z1 = 0; s32 z2 = 0;
    goto cond;
body:
    if (registry->registeredObjects[registryIndex] != 0 && objectAddress == registry->registeredObjects[registryIndex]) {
        registry->registeredObjects[registryIndex] = z1;
        registry->objectCount--;
    }
    if (registry->orderedObjects[registryIndex] != 0 && objectAddress == registry->orderedObjects[registryIndex]) {
        registry->orderedObjects[registryIndex] = z2;
    }
    registryIndex++;
cond:
    if (registryIndex < 0x1c) goto body;
}
