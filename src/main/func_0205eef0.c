#include "types.h"

extern BOOL func_0205ec1c(void *n);
extern u32 func_0205ee10(void *s, void *n);

u32 func_0205eef0(void *s, void *n)
{
    if (func_0205ec1c(n) == 0) return 1;
    if (func_0205ee10(s, n) == 0) return 0;
    return 1;
}
