#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211bff8[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 abs(s32);
s32 func_0203b810(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211bff8, &a);
    s->f208 = abs(a);
    return 2;
}
