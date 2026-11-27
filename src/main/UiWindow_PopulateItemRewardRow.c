#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x5c]; u8 b80; u8 pad81; u16 h82; u8 pad84[0xc]; u8 b90[1]; } O;
extern const u16 gUiWindowItemRewardRowElementIds[];
extern void *UiElement_FindById(void *a, s32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiImage_SetTexture(void *a, void *b);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *a, u32 b);
extern void UiImage_QueueTextureUpload(void *a, u32 b, void *c, s32 d);
extern void UiImage_SetPaletteIndex(void *a, u32 b);
extern void UiImage_SetTextureRectIndex(void *a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
void UiWindow_PopulateItemRewardRow(O *o, void *p)
{
    s32 i;
    void *q;
    u32 r;
    i = 0;
    goto cond;
body:
    UiElement_SetVisibleWithChildren(UiElement_FindById(o->b24, gUiWindowItemRewardRowElementIds[i]), o->b80 == i);
    i++;
cond:
    if (i < 3) goto body;
    q = UiElement_FindById(o->b24, 3);
    UiImage_SetTexture(q, p);
    r = ItemIcon_CopyTextureAndGetPaletteIndex(o->b90, o->h82) & 0xff;
    UiImage_QueueTextureUpload(q, o->b80, o->b90, 0x80);
    UiImage_SetPaletteIndex(q, r);
    UiImage_SetTextureRectIndex(q, o->b80);
    UiText_SetMessage(UiElement_FindById(o->b24, 4), (u16)(o->h82 + 0x2af8), 0);
}
