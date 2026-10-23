#include "types.h"
typedef struct { u8 pad[0x20c]; s32 f20c; } S;
extern const char data_0211bffc[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020197cc(s32);
s32 func_0203b844(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211bffc, &a);
    s->f20c = func_020197cc(a);
    return 2;
}
