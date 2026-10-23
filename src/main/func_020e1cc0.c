#include "types.h"

extern s32 func_0205355c(void);
extern void func_0205373c(s32 a);

void func_020e1cc0(s32 a)
{
    s32 r;
    if (a != -1) {
        r = func_0205355c();
        if (r != 4 && r != 5 && r != 6) {
            func_0205373c(a);
        }
    }
}
