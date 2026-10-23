#include "types.h"
extern s32 data_021315ec;
extern s32 func_02030e0c(void *a, s32 b, s32 c);
extern void func_020d6d4c(void *a);
BOOL func_020d6cec(void *a, s32 b, s32 c)
{
    data_021315ec++;
    if (func_02030e0c(a, b, c) == 0) {
        return 0;
    }
    func_020d6d4c(a);
    return 1;
}
