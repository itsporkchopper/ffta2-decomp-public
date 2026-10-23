#include "types.h"

extern s32 data_02132e58;
extern s32 func_ov012_02137440(void);
extern void func_02041e10(void);

BOOL func_021133d0(void)
{
    if (func_ov012_02137440() != 0) {
        if (data_02132e58 != 0) {
            func_02041e10();
            data_02132e58 = 0;
        }
        return 1;
    }
    return 0;
}
