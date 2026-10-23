#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dca4[];
s32 func_020d83f8(void *s)
{
    s32 a;
    s32 *b, *c;
    func_01ff9218(s, data_0211dca4, &a, &b, &c);
    switch (a) {
    case 0: *b = 0; *c = 1; break;
    case 1: *b = -1; *c = 0; break;
    case 2: *b = 1; *c = 0; break;
    case 3: *b = 0; *c = -1; break;
    default: *b = 0; *c = 0; break;
    }
    return 2;
}
