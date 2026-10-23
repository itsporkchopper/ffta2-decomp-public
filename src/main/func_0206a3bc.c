#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020672ec(void);
extern const char data_0211c5d4[];
extern void func_020dfdf4(s32);
s32 func_0206a3bc(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c5d4, &a);
    func_020dfdf4((u8)a);
    return 2;
}
