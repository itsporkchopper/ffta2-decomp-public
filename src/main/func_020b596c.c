#include "types.h"

extern void *func_020b58d0(s32 id);
extern u32 func_020b5278(void *r, s32 id);

u32 func_020b596c(s32 id)
{
    return func_020b5278(func_020b58d0(id), 0x4a);
}
