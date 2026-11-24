#include "types.h"

extern void OSi_FreeCartridgeBus(void);
extern s32 OSi_DoUnlockByWord(u32, u32, void (*)(void), u32);

s32 OS_UnlockCartridge(u32 a)
{
    return OSi_DoUnlockByWord(a, 0x27fffe8, OSi_FreeCartridgeBus, 1);
}
