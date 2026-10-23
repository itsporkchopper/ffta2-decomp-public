#include "types.h"

extern s32 func_0209179c(s32);
extern void func_020423a0(void);
extern void func_0209178c(s32, s32);
extern void func_02042630(void);

void func_02098edc(s32 a)
{
    if (func_0209179c(a) != 0) {
        func_020423a0();
        func_0209178c(a, 0);
    }
    if (a == 1) {
        if (func_0209179c(2) != 0) {
            func_02042630();
            func_0209178c(2, 0);
        }
    }
}
