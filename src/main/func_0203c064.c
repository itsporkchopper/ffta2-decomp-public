#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c074[];
extern void func_01ff9218(void *, const char *, ...);
s32 func_0203c064(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c074, &a);
    s->f208 = 0;
    return 2;
}
