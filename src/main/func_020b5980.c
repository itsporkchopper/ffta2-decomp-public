#include "types.h"

extern u32 func_020b4e18(void *w, s32 id);
extern u32 func_0208a674(u32 a, u32 b);

u32 func_020b5980(void *w, u32 b)
{
    u32 v = func_020b4e18(w, 0x27);

    if (v == 0) {
        return 0;
    }
    return func_0208a674(v, b);
}
