#include "types.h"
extern u16 MenuWidget_GetListPayloadValue(u32 a);
typedef struct E { u8 a[12]; } E;
typedef struct S { u8 n; u8 cur; u8 pad[0x402]; E e[1]; } S;
u32 MenuWidget_TryGetListSelectionResult(u8 *a, u8 *out)
{
    u8 v = a[0x87];
    if (v == 0) {
        return 0;
    }
    switch (v) {
    case 0:
        return 0;
    default:
        break;
    }
    if (out != 0) {
        S *p;
        out[0] = v;
        p = *(S **)(a + 0xa8);
        out[1] = p->e[p->cur].a[0];
        *(u16 *)(out + 2) = MenuWidget_GetListPayloadValue(*(u32 *)(a + 0xb4));
    }
    return 1;
}
