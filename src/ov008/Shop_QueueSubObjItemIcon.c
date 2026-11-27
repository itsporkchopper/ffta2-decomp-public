#include "types.h"

typedef struct {
    u8 pad[0x44];
    u32 f44;
    u8 pad1[4];
    u8 f4c;
} S;
typedef struct {
    u8 pad[0x1c];
    u8 *f1c;
} H;

extern S gShopRecipePreviewSelection;
extern H gShopSubDisplaySpriteLoad;
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *buf, u32 a);
extern void *Mem_AllocByCategory(u32 a, u32 b);
extern void Graphics_ConvertIndexedImageToTiles(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void TransferQueue_Push(u32 a, u8 *b, u32 c, u32 d);
extern void TransferQueue_PushAndFree(u32 a, u8 *b, void *c, u32 d);

void Shop_QueueSubObjItemIcon(u32 a)
{
    u8 buf[0x80];
    void *p;
    if (a == 0) {
        gShopRecipePreviewSelection.f4c = 11;
        TransferQueue_Push(0x23, gShopSubDisplaySpriteLoad.f1c + 0x380, gShopRecipePreviewSelection.f44, 0x80);
        return;
    }
    gShopRecipePreviewSelection.f4c = ItemIcon_CopyTextureAndGetPaletteIndex(buf, a) + 13;
    p = Mem_AllocByCategory(0x80, 0);
    Graphics_ConvertIndexedImageToTiles(p, buf, 0, 3, 16, 16, 0);
    TransferQueue_PushAndFree(0x23, gShopSubDisplaySpriteLoad.f1c + 0x380, p, 0x80);
}
