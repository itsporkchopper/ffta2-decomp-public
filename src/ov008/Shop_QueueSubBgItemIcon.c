#include "types.h"

extern u32 gShopSubBgIconSlotAddresses[];
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *buf, u32 a);
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void Graphics_ConvertIndexedImageToTiles(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void SubBgChar_QueueTransfer(u32 a, void *b, u32 c, u32 d, u32 e);
extern void TransferQueue_PushAndFree(u32 a, u32 b, void *c, u32 d);
extern void Shop_QueueSubBgIconFallback(u32 i);

void Shop_QueueSubBgItemIcon(u32 idx, u32 a1)
{
    u8 buf[0x80];
    u8 q;
    void *p;
    u32 r6;
    u32 r7;
    u16 *h1;
    u16 *h2;
    if (a1 == 0) {
        Shop_QueueSubBgIconFallback(idx);
        return;
    }
    q = ItemIcon_CopyTextureAndGetPaletteIndex(buf, a1);
    p = Mem_AllocByCategory(0x80, 0);
    Graphics_ConvertIndexedImageToTiles(p, buf, 0, 3, 16, 16, 0);
    SubBgChar_QueueTransfer(1, p, gShopSubBgIconSlotAddresses[idx], 0x80, 1);
    switch (idx) {
    case 0:
        r6 = 0xd2;
        r7 = r6 + 0x40;
        break;
    case 1:
        r6 = 0x1d2;
        r7 = r6 + 0x40;
        break;
    case 2:
        r6 = 0x2d2;
        r7 = r6 + 0x40;
        break;
    default:
        r7 = r6 = 0;
        break;
    }
    h1 = Mem_AllocByCategory(4, 0);
    h2 = Mem_AllocByCategory(4, 0);
    h1[0] = (gShopSubBgIconSlotAddresses[idx] >> 5) | ((q + 13) << 12);
    h1[1] = h1[0] + 1;
    h2[0] = h1[0] + 2;
    h2[1] = h1[0] + 3;
    TransferQueue_PushAndFree(0x19, r6, h1, 4);
    TransferQueue_PushAndFree(0x19, r7, h2, 4);
}
