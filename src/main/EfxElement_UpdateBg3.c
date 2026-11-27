#include "types.h"

extern s32 EfxElement_UpdateCommonState(void);
extern void EfxElement_EvaluateBg3Curves(void *p);

s32 EfxElement_UpdateBg3(void *p)
{
    s32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    EfxElement_EvaluateBg3Curves(p);
    return r;
}
