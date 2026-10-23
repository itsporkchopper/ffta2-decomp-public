#include "types.h"
extern u8 *func_02053150(s32 id);
u16 func_020566ec(s32 id)
{
    return *(u16 *)(func_02053150(id) + 0x830);
}
