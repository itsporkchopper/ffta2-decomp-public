#include "types.h"
extern void *func_020313d0(void *a);
extern void Fog_UpdateParameters(void *a);
void *func_020d6d28(void *a)
{
    void *r = func_020313d0(a);
    if (r == 0) {
        return r;
    }
    Fog_UpdateParameters(a);
    return r;
}
