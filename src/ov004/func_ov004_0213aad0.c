#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern const G data_ov004_0213e0c8;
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
    u8 *P = data_ov004_0213e0c8.p;
    int v;
    E *e = (E *)(P + 0xa10) + idx;
    int y;
    int x;

    y = x = 0;
    switch (*(u32 *)(P + idx * 4 + 0x68)) {
    case 0: v = 3; break;
    case 1: v = 1; break;
    case 2: v = 9; break;
    case 3:
        if (*(s8 *)(P + idx + 0x92) != 100) {
            y = 5;
            x = (s32)(*(u32 *)(P + *(s8 *)(P + 0x96d) * 4 + 0xf0) - *(u32 *)(P + 0x60));
        }
        v = 6;
        break;
    case 4:
    case 5: v = 0x12; break;
    default: v = 0; break;
    }
    if (*(s8 *)(P + idx + 0x8c) != 0) v = 0;
    e->b = v;
    *(u8 *)(data_ov004_0213e0c8.p + idx + 0x8c) = 0;
    *(u8 *)(data_ov004_0213e0c8.p + idx + 0x80) = y;
    *(s32 *)(data_ov004_0213e0c8.p + idx * 4 + 0x98) = x;
    *(s32 *)(data_ov004_0213e0c8.p + idx * 4 + 0xb0) = x;
}
