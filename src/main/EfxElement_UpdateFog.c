#include "types.h"
extern void *EfxElement_UpdateCommonState(void *a);
extern void Fog_UpdateParameters(void *a);
void *EfxElement_UpdateFog(void *a)
{
    void *r = EfxElement_UpdateCommonState(a);
    if (r == 0) {
        return r;
    }
    Fog_UpdateParameters(a);
    return r;
}
