#include "types.h"

extern u32 EfxElement_UpdateCommonState(void);
extern void func_02040f7c(void *s);

u32 EfxElement_UpdateOamSprites(void *s)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) {
        return r;
    }
    func_02040f7c(s);
    return r;
}
