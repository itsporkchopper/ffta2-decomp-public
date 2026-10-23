#include "types.h"

extern u32 func_020313d0(void);
extern void func_02040f7c(void *s);

u32 func_02040f58(void *s)
{
    u32 r = func_020313d0();
    if (r == 0) {
        return r;
    }
    func_02040f7c(s);
    return r;
}
