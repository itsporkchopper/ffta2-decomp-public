#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *func_020f1494(u32);
extern void func_020f1358(u32, s32);
void func_020f154c(u8 *a, s32 b)
{
    s32 i;
    if (a == 0) return;
    i = 0;
    goto c;
b:  {
        u32 id = *(u16 *)(a + i * 2 + 0x44);
        if (id >= 1 && id <= 0x19b && b != 0) {
            E *p;
            func_020f1358(id, 1);
            p = func_020f1494(id);
            if (p->b2 < 99) p->b2 = p->b2 + 1;
        }
    }
    i++;
c:  if (i < 5) goto b;
}
