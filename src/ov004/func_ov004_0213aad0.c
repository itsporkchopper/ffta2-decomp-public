#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct {
    u16 a;
    u16 b;
    s8 c;
    s8 d;
    u16 pad;
    s32 e;
} E;

void func_ov004_0213aad0(int idx)
{
    E *e;
    int y;
    int x;
    int v;
    u8 *P;

    P = data_ov004_0213e0c8.p;
    e = (E *)(P + 0xa10) + idx;
    y = x = 0;
    switch (*(u32 *)(P + idx * 4u + 0x68u)) {
    case 0: v = 3; break;
    case 1: v = 1; break;
    case 2: v = 9; break;
    case 3:
        if (*(s8 *)(P + idx + 0x92u) != 100) {
            y = 5;
            x = (s32)(*(u32 *)(P + *(s8 *)(P + 0x96d) * 4 + 0xf0) - *(u32 *)(P + 0x60));
        }
        v = 6;
        break;
    case 4:
    case 5: v = 0x12; break;
    default: v = 0; break;
    }
    if (*(s8 *)(P + idx + 0x8cu) != 0) v = 0;
    e->b = v;
    *(u8 *)(data_ov004_0213e0c8.p + idx + 0x8cu) = 0;
    *(u8 *)(data_ov004_0213e0c8.p + idx + 0x80u) = y;
    *(s32 *)(data_ov004_0213e0c8.p + idx * 4u + 0x98u) = x;
    *(s32 *)(data_ov004_0213e0c8.p + idx * 4u + 0xb0u) = x;
}
