#include "types.h"

extern void OSi_FreeCardBus(void);
extern s32 OS_UnlockByWord(u32, u32, void (*)(void));

s32 OS_UnlockCard(u32 a)
{
    return OS_UnlockByWord(a, 0x27fffe0, OSi_FreeCardBus);
}
