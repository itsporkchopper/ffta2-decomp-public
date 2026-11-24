#include "types.h"

extern void OSi_AllocateCartridgeBus(void);
extern s32 OSi_DoTryLockByWord(u32, u32, void (*)(void), u32);

s32 OS_TryLockCartridge(u32 a)
{
    return OSi_DoTryLockByWord(a, 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
