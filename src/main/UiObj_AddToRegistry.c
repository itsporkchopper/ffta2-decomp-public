#include "types.h"

extern u32 gUiObjectRegistry[];

s32 UiObj_AddToRegistry(u32 objectAddress)
{
    u32 *registryWords = gUiObjectRegistry;
    s32 registryIndex = 0;
    goto cond;
body:
    if (registryWords[registryIndex] == 0) {
        registryWords[registryIndex] = objectAddress;
        registryWords[0x38]++;
        return 1;
    }
    registryIndex++;
cond:
    if (registryIndex < 0x1c) goto body;
    return 0;
}
