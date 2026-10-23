#include "types.h"
typedef struct { u16 a, b, c, d; } H;
extern void func_020835a4(u32 a, u32 b, void *c, u32 d);
void *func_020e8ba8(H *h)
{
    u32 u;
    u8 *p = (u8 *)h + h->c * 16;
    func_020835a4(1, u, p, h->d << 4);
    return p;
}
