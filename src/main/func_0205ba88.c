#include "types.h"
#pragma opt_propagation off
extern s32 func_0205ee10(void *, void *);
extern s32 func_0205ebac(void *, void *, void *);

BOOL func_0205ba88(void *a, void *b)
{
    u32 v;
    BOOL fl;
    if (func_0205ee10(a, b) == 0) {
        return 0;
    }
    fl = func_0205ebac(a, b, &v) == 0 ? 0 : (fl = 0, 1);
    return fl;
}
