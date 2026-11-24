#include "types.h"
extern void *EfxElement_UpdateCommonState(void *a);
extern void func_020d66dc(void *a);
void *func_020d66b8(void *a)
{
    void *r = EfxElement_UpdateCommonState(a);
    if (r == 0) {
        return r;
    }
    func_020d66dc(a);
    return r;
}
