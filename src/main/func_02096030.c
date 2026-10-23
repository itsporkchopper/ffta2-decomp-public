#include "types.h"

extern s32 func_020ba37c();
extern void func_0206d63c(void);
extern void func_020ba308(s32 a);

void func_02096030(void)
{
    s32 r = func_020ba37c();

    if (r == 0) {
        return;
    }
    func_0206d63c();
    func_020ba308(r);
}
