#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
extern void func_020a4600(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);

void func_ov004_02135a2c(u8 *self, s32 a, s32 b, s32 c)
{
    u32 v = *(u32 *)(data_ov004_0213e0c8.q + 0x58);
    if (v == 0) return;
    func_020a4600(v, a, b, c, 0, 1, 0x1f, *(u32 *)(self + 0x44));
}
