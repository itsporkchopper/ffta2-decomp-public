#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211d3e4[];
extern void **data_02131168;
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020635d0(void *, s32);
extern s32 func_020c670c(void *, s32, s32, s32, void *);
s32 func_020c18e0(S *s)
{
    s32 a;
    void *p;
    s32 x, y;
    func_01ff9218(s, data_0211d3e4, &a);
    p = *data_02131168;
    x = func_020635d0(p, 0x1e);
    y = func_020635d0(p, 0x1d);
    s->f208 = func_020c670c(data_02131168, a, x, y, p);
    return 2;
}
