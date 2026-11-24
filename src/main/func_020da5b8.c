#include "types.h"

extern const char data_0211abe0[];
extern s32 ScriptVm_DispatchNativeFunction(s32, s32, const char *, s32);
extern void func_020ee244(s32, s32);

void func_020da5b8(s32 a, s32 b)
{
    if (ScriptVm_DispatchNativeFunction(a, b, data_0211abe0, 0x73) < 0) {
        func_020ee244(a, b);
    }
}
