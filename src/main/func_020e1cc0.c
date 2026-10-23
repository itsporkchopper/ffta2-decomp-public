#include "types.h"

extern s32 func_0205355c(void);
extern s32 func_0205373c(s32 a);

s32 func_020e1cc0(s32 a)
{
    s32 r;
    if (a == -1) {
        return a;
    }
    r = func_0205355c();
    if (r != 4 && r != 5 && r != 6) {
        goto go;
    }
    return r;
go:
    return func_0205373c(a);
}
