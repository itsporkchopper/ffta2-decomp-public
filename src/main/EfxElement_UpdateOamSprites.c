#include "types.h"

extern u32 EfxElement_UpdateCommonState(void);
extern void EfxElement_UpdateOamSpriteCurves(void *s);

u32 EfxElement_UpdateOamSprites(void *s)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) {
        return r;
    }
    EfxElement_UpdateOamSpriteCurves(s);
    return r;
}
