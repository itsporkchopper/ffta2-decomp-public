#include "types.h"

extern void func_020f5aa4(void);
extern void func_020f5a74(void);

void func_02098dec(s32 a, s32 b)
{
    if (a == 0) return;
    if (b == 0xff) {
        func_020f5aa4();
    } else {
        func_020f5a74();
    }
}
