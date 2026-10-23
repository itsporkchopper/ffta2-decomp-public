#include "types.h"
typedef struct { u16 a, b, c, d; } H;
extern void func_020835a4(u32 a, u32 b, void *c, u32 d);
void *func_020e8b7c(H *h)
{
    u32 u;
    u8 *p = (u8 *)h + h->a * 16;
    func_020835a4(0, u, p, h->b << 4);
    return p;
}
