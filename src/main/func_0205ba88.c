#include "types.h"

extern s32 func_0205ee10(void *, void *);
extern s32 func_0205ebac(void *, void *, void *);

BOOL func_0205ba88(void *a, void *b)
{
    u32 v;
    if (func_0205ee10(a, b) == 0) {
        return 0;
    }
    return func_0205ebac(a, b, &v) != 0;
}
