#include "types.h"
extern void *EfxElement_UpdateCommonState(void *a);
extern void EfxElement_ApplySceneColorAndTransforms(void *a);
void *EfxElement_UpdateSceneColorAndTransforms(void *a)
{
    void *r = EfxElement_UpdateCommonState(a);
    if (r == 0) {
        return r;
    }
    EfxElement_ApplySceneColorAndTransforms(a);
    return r;
}
