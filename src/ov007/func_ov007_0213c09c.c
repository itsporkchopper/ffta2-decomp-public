#include "types.h"

extern void func_020b1cfc(int, int, void *, void *);
extern void func_ov007_0213be30(void);

void func_ov007_0213c09c(u8 a, u8 b)
{
    struct { u32 x; u8 *p; u32 y; } s;
    u8 buf[4];
    buf[0] = a;
    buf[1] = b;
    s.p = buf;
    func_020b1cfc(0, 0x1cc, func_ov007_0213be30, &s);
}
