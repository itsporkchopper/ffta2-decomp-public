#include "types.h"
extern void *EfxElement_UpdateCommonState(void *a);
extern void Fog_UpdateParameters(void *a);
void *func_020d6d28(void *a)
{
    void *r = EfxElement_UpdateCommonState(a);
    if (r == 0) {
        return r;
    }
    Fog_UpdateParameters(a);
    return r;
}
