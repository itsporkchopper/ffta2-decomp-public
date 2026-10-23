#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211d3ec[];
extern S *data_02131168;
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020c7be8(void *, s32, s32, u16 *);
s32 func_020c1984(S *s)
{
    s32 a, b;
    s32 *c;
    u16 x;
    func_01ff9218(s, data_0211d3ec, &a, &b, &c);
    s->f208 = func_020c7be8(data_02131168, a, b, &x);
    *c = x;
    return 2;
}
