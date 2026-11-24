#include "types.h"

extern u32 data_021326e8[];
extern void func_0210de1c(u32 idx, u32 a);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *buf);
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void func_02085c0c(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void SubBgChar_QueueTransfer(u32 a, void *b, u32 c, u32 d, u32 e);
extern void TransferQueue_PushAndFree(u32 a, u32 b, void *c, u32 d);

void func_0210de50(u32 idx, u32 flag, u32 sub)
{
    u8 buf[0x80];
    u32 r5;
    void *r8;
    u32 r7;
    u32 a;
    u32 b;
    u16 *p;
    u16 *q;

    if (flag == 0) {
        func_0210de1c(idx, sub);
        return;
    }
    r5 = (u8)ItemIcon_CopyTextureAndGetPaletteIndex(buf);
    r8 = Mem_AllocByCategory(0x80, 0);
    func_02085c0c(r8, buf, 0, 3, 0x10, 0x10, 0);
    SubBgChar_QueueTransfer(sub, r8, data_021326e8[idx], 0x80, 1);
    switch (sub) {
    case 0: r7 = 0x18; break;
    case 1: r7 = 0x19; break;
    case 2: r7 = 0x1a; break;
    case 3: r7 = 0x1b; break;
    }
    switch (idx) {
    case 0: a = 0x1e2; b = a + 0x40; break;
    case 1: a = 0xa2; b = 0xe2; break;
    case 2: a = 0x122; b = a + 0x40; break;
    case 3: a = 0x1a2; b = a + 0x40; break;
    case 4: a = 0x222; b = a + 0x40; break;
    case 5: a = 0x2a2; b = a + 0x40; break;
    case 6: a = 0x244; b = 0x284; break;
    default: a = 0; b = a; break;
    }
    p = Mem_AllocByCategory(4, 0);
    q = Mem_AllocByCategory(4, 0);
    p[0] = (data_021326e8[idx] >> 5) | ((r5 + 0xd) << 12);
    p[1] = p[0] + 1;
    q[0] = p[0] + 2;
    q[1] = p[0] + 3;
    TransferQueue_PushAndFree(r7, a, p, 4);
    TransferQueue_PushAndFree(r7, b, q, 4);
}
