#include "types.h"
typedef struct { u8 a : 4; u8 b : 3; u8 c : 1; } S;
extern S *func_020f21b8();
extern void func_020f2ec0(u32, s32, s32);
void func_020f5b0c(u32 x)
{
    switch (func_020f21b8()->a) {
    case 5:
        func_020f2ec0(x, 6, 0);
        break;
    case 10:
        func_020f2ec0(x, 11, 0);
        break;
    }
}
