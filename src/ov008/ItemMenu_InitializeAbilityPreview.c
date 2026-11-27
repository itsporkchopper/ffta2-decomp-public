#include "types.h"

typedef struct {
    u8 pad[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} W;

typedef struct {
    W *f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 f14;
} G;

typedef struct {
    u8 pad0[0x24];
    u8 base[0x58];
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u8 pad1[0x1d0 - 0x8c];
    u16 f1d0;
    u16 f1d2;
    u16 f1d4;
    u8 f1d6;
    u8 f1d7;
} O;

extern G *gItemMenuAbilityPreviewContext;
extern u8 gItemMenuAbilityPreviewTransitions[];

extern void UiElements_SetTextBufferSlotBlockCount(void *p, u32 a);
extern W *UiElements_BuildFromLayout(void *p, W *w, u32 a, void *o);
extern u32 *UiElement_FindById(void *p, u32 a);
extern void UiObj_SetHitTestEnabled(u32 a, u32 b);
extern void UiList_SetItemDrawCallback(u32 a, void *f);
extern void UiObj_ConfigureTransitions(void *o, void *p);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void ItemMenu_DrawAbilityPreviewRow(void);

void ItemMenu_InitializeAbilityPreview(O *o)
{
    W *w;
    w = gItemMenuAbilityPreviewContext->f0;
    o->f1d0 = gItemMenuAbilityPreviewContext->f14;
    o->f88 = gItemMenuAbilityPreviewContext->f4;
    o->f84 = gItemMenuAbilityPreviewContext->f8;
    o->f1d4 = 0xffff;
    o->f1d7 = 1;
    if (o != 0) {
        UiElements_SetTextBufferSlotBlockCount(o->base, 0);
    }
    if (o == 0) {
        w = 0;
    } else {
        w = UiElements_BuildFromLayout(o->base, w, 0x10, o);
    }
    o->f7c = UiElement_FindById(o->base, 0xb)[5];
    UiObj_SetHitTestEnabled(o->f7c, 0);
    UiList_SetItemDrawCallback(o->f7c, ItemMenu_DrawAbilityPreviewRow);
    UiObj_ConfigureTransitions(o, gItemMenuAbilityPreviewTransitions);
    UiObj_SetRect(o, w->f4, w->f6, w->f8, w->fa);
}
