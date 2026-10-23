#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char data_0211d430[];
extern G *data_02131168;
extern void func_01ff9218(void *, const char *, ...);
extern u8 func_020b5424(s32, s32);
s32 func_020c1c88(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211d430, &a);
    data_02131168->f0 = a;
    data_02131168->f4 = func_020b5424(a, 0x2e);
    data_02131168->f5 = func_020b5424(a, 0x2f);
    return 2;
}
