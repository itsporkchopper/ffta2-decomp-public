#include "types.h"

extern u32 func_020b4e18(void *w, s32 id);
extern u32 func_020b5278(void *r, s32 id);

u32 func_020b5424(void *w, s32 id)
{
    u32 r = 0;

    if (w != 0) {
        r = func_020b4e18(w, 1);
    }
    return func_020b5278((void *)r, id);
}
