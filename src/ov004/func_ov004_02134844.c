#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
extern s32 func_020e8a70(s32);

void func_ov004_02134844(s32 a)
{
    u16 b;
    *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa0) = 0xabea;
    if (func_020e8a70(a) == 0) {
        b = 0xabe9;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0x9e) = b;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa2) = b + 2;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa4) = b + 3;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa6) = b + 4;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa8) = b + 5;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xaa) = b + 6;
    } else {
        b = 0xabf0;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0x9e) = b;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa2) = b + 1;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa4) = b + 2;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa6) = b + 3;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xa8) = b + 4;
        *(u16 *)(data_ov004_0213e0c8.q + 0x8d00 + 0xaa) = b + 5;
    }
}
