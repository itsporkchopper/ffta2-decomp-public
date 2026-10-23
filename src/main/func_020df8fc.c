#include "types.h"

extern s32 data_02131644;
extern char data_02131688[];
extern void func_020db0e0(void);
extern void func_020b1cfc(s32 a, s32 b, void *c, void *d);

void func_020df8fc(char *s)
{
    struct { s32 a; char *b; s32 c; } t;

    if (data_02131644 != 0) return;
    if (s == 0) s = data_02131688;
    t.b = s;
    func_020b1cfc(0, 0x1ac, func_020db0e0, &t);
}
