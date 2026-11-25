#include "types.h"

extern u32 gUiObjectRegistry[];

s32 UiObj_AddToRegistry(u32 objectAddress)
{
    u32 *registryWords = gUiObjectRegistry;
    s32 i = 0;
    goto cond;
body:
    if (registryWords[i] == 0) {
        registryWords[i] = objectAddress;
        registryWords[0x38]++;
        return 1;
    }
    i++;
cond:
    if (i < 0x1c) goto body;
    return 0;
}
