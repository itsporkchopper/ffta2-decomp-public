#include "types.h"

extern void OSi_AllocateCardBus(void);
extern s32 OS_LockByWord(u32, u32, void (*)(void));

s32 OS_LockCard(u32 a)
{
    return OS_LockByWord(a, 0x27fffe0, OSi_AllocateCardBus);
}
