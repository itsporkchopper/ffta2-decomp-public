#include "types.h"

extern s32 data_02131644[];
extern char data_02131688[];
extern void func_020db730(void);
extern void func_020b1cfc(s32 a, s32 b, void *c, void *d);

void func_020df9d4(char *s)
{
    struct { s32 a; char *b; s32 c; } t;

    if (data_02131644[15] != 0) return;
    if (s == 0) s = data_02131688;
    t.b = s;
    t.c = 0;
    func_020b1cfc(0, 0x20c, func_020db730, &t);
}
