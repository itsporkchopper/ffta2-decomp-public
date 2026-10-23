#include "types.h"
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *func_020f1494(u32);
u32 func_020f15c4(u32 a)
{
    E *p;
    if (a < 1 || a > 0x19b) return 0;
    p = func_020f1494(a);
    if (p != 0) {
        if (p->b2 > 0) p->b2 = p->b2 - 1;
    }
    return 1;
}
