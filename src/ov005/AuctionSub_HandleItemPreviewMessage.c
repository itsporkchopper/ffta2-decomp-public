#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { u8 pad[0x24]; u8 sub24[0x20]; } Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *gAuctionSub;
extern T16 gAuctionSubItemPreviewTransitionStorage;

extern u8 *Auction_GetSavedState(void);
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(void *, u16, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, u32, void *, u32);
extern void UiImage_SetPaletteIndex(void *, u32);
extern s32 Stub_ReturnZero(void *, u32);

s32 AuctionSub_HandleItemPreviewMessage(Obj *o, s32 *msg)
{
    T16 t;
    P *p;
    u8 *q;
    void *w;
    u32 v;

    q = Auction_GetSavedState();
    if (msg[0] == 1) {
        u32 x = *(u32 *)(gAuctionSub + 0x38);
        if (o != 0) {
            p = UiElements_BuildFromLayout(o->sub24, x, 0xa, o);
        } else {
            p = 0;
        }
        v = *(u16 *)(q + 0x5c + *(s32 *)(gAuctionSub + 0x3e8) * 2) + 0x2af8;
        w = UiElement_FindById(o->sub24, 5);
        UiText_SetMessage(w, v, 0);
        UiObj_SetRect(o, p->s4, p->s6, p->h8, p->ha);
        t = gAuctionSubItemPreviewTransitionStorage;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        w = UiElement_FindById(o->sub24, 2);
        UiImage_SetTexture(w, *(u32 *)(gAuctionSub + 0x3fc));
        UiImage_QueueTextureUpload(w, 0, gAuctionSub + 0x400, 0x80);
        UiImage_SetPaletteIndex(w, *(u32 *)(gAuctionSub + 0x480));
    } else {
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
