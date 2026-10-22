#include "types.h"

typedef struct { u8 *p; u32 n; } K;

extern K data_0211b9a4;
extern void func_02009594(void *, u32, u32);
extern void func_02009650(u8 *, void *, u32);
extern void func_0200d1ec(void *, u32, u32, void *, u32);

BOOL func_0200cb24(u8 *a, u32 b, u32 c)
{
    u32 h[5];
    u8 buf[0x40];
    u32 i;
    u32 *p;

    func_02009594(h, 0, 0x14);
    func_02009650(data_0211b9a4.p, buf, data_0211b9a4.n);
    func_0200d1ec(h, b, c, buf, data_0211b9a4.n);
    p = h;
    i = 0;
    do {
        if (*p != *(u32 *)(a + i)) {
            break;
        }
        i += 4;
        p++;
    } while (i < 0x14);
    return i == 0x14;
}
