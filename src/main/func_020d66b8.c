#include "types.h"
extern void *func_020313d0(void *a);
extern void func_020d66dc(void *a);
void *func_020d66b8(void *a)
{
    void *r = func_020313d0(a);
    if (r == 0) {
        return r;
    }
    func_020d66dc(a);
    return r;
}
