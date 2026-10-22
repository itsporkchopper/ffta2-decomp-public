#include "types.h"

extern u16 func_ov007_02137b98(u32 a);

typedef struct E { u8 a[12]; } E;
typedef struct S { u8 n; u8 cur; u8 pad[0x402]; E e[1]; } S;

static inline u32 chk(u8 *a)
{
    if (a[0x87] == 0) {
        return 0;
    }
    return 1;
}

u32 func_ov007_02138ba4(u8 *a, u8 *out)
{
    u8 v = a[0x87];
    if (v == 0) {
        return 0;
    }
    if (chk(a) == 0) {
        return 0;
    }
    if (out != 0) {
        S *p;
        out[0] = v;
        p = *(S **)(a + 0xa8);
        out[1] = p->e[p->cur].a[0];
        *(u16 *)(out + 2) = func_ov007_02137b98(*(u32 *)(a + 0xb4));
    }
    return 1;
}
