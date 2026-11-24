#include "types.h"

extern s32 OS_UnlockCartridge(u32);

s32 OS_UnlockCartridgeAlias(u32 a)
{
    return OS_UnlockCartridge(a);
}
