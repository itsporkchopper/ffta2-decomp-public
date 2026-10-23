#include "types.h"

typedef struct { u8 pad[2]; u8 f2; } Q;
extern Q *func_02038ab4(s32, s32);
extern void func_02009650(void *, void *, s32);

u8 *func_02038be8(u8 *p, s32 n)
{
    Q *q = func_02038ab4(p[0], p[1]);
    if (q == 0) return 0;
    func_02009650(p + 4, q, 4);
    func_02009650(p + 8, (u8 *)q + 4, q->f2);
    return p + n;
}
