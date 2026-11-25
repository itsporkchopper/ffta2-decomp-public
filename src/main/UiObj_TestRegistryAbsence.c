#include "types.h"

extern u32 gUiObjectRegistry[];

s32 UiObj_TestRegistryAbsence(u32 targetAddress)
{
    u32 *registryWords = gUiObjectRegistry;
    s32 i = 0;
    u32 entryAddress;

    if (targetAddress != 0) goto l2;
    goto c1;
b1:
    if (registryWords[i] != 0) {
        return 0;
    }
    i++;
c1:
    if (i < 0x1c) goto b1;
    entryAddress = 0;
    goto end;
b2:
    entryAddress = registryWords[i];
    if (entryAddress != 0 && targetAddress == entryAddress) {
        return 0;
    }
    i++;
l2:
    if (i < 0x1c) goto b2;
end:
    return 1;
}
