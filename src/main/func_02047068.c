#include "types.h"
typedef struct { u8 p0[0x11]; u8 a; u8 p1[3]; u8 b; u8 p2[3]; u8 c; u8 p3[3]; u8 d; } S;
extern S *func_020cb068(void);
BOOL func_02047068(void)
{
    S *s = func_020cb068();
    if (s->a == 0xa9) return 1;
    if (s->b == 0xa9) return 1;
    if (s->c == 0xa9) return 1;
    return s->d == 0xa9;
}
