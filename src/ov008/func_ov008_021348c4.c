#include "types.h"

extern BOOL func_ov008_02137690(void);
extern void func_020e0bfc(u32 a, u32 b);

void func_ov008_021348c4(void)
{
    if (func_ov008_02137690()) {
        func_020e0bfc(0x4b, 1);
    } else {
        func_020e0bfc(0x4b, 0);
    }
}
