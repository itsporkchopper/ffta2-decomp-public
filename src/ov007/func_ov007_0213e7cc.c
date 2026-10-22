#include "types.h"

extern void func_02009594(void *p, u32 v, u32 n);
extern void func_0201ebc8(u8 *p, s32 a, s32 b, s32 c, s32 d);
extern void func_ov007_0213e738(u8 *p);

void func_ov007_0213e7cc(u8 *p, s16 a, s16 b, u16 n)
{
    if (p == 0) {
        return;
    }
    if (n <= 1) {
        n = 0;
    } else {
        n = n - 1;
    }
    if (n == 0) {
        func_02009594(p + 0x8c, 0, 0x16);
        func_02009594(p + 0xa2, 0, 0x16);
        *(s16 *)(p + 0x84) = a;
        *(s16 *)(p + 0x86) = b;
        func_ov007_0213e738(p);
        return;
    }
    if (*(s16 *)(p + 0x84) != a) {
        func_0201ebc8(p + 0x8c, *(s16 *)(p + 0x84), 0, a, (s16)n);
    }
    if (*(s16 *)(p + 0x86) != b) {
        func_0201ebc8(p + 0xa2, *(s16 *)(p + 0x86), 0, b, (s16)n);
    }
}
