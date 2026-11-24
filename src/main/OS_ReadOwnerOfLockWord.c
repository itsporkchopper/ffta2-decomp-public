#include "types.h"

u32 OS_ReadOwnerOfLockWord(u16 *p)
{
    return p[2];
}
