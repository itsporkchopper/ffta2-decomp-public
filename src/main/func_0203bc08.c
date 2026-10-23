#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211c028[];
extern void func_020a2ae8(s32);
extern void func_020a2b0c(s32);
s32 func_0203bc08(S *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211c028, &a, &b);
    switch (a) {
    case 0: func_020a2ae8(b); break;
    case 1: func_020a2b0c(b); break;
    }
    return 2;
}
