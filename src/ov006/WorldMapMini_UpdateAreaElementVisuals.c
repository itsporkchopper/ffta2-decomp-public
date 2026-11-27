#include "types.h"
#pragma opt_lifetimes off

typedef struct F {
    u8 pad0[8];
    u32 flags;
} F;

typedef struct G {
    u8 pad[0x50];
    u8 b50;
    u8 b51;
    u8 b52;
    u8 b53;
} G;

typedef struct B5 {
    u8 b[5];
} B5;

typedef struct W {
    u8 pad[0x9c];
    u8 f9c : 1;
} W;

extern G *gWorldMapMiniRuntimeState;
extern s8 gAuctionSelectedAreaId;
extern B5 gWorldMapMiniAreaElementColorSelectors;
extern F *UiElement_FindById(void *, u32);
extern F *UiElement_GetFollowingElement(void *, s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void UiElement_SetColor(void *, u32);
extern void UiImage_SetPaletteBank(void *, u32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern W *Auction_GetSavedState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);

void WorldMapMini_UpdateAreaElementVisuals(s32 id, u8 *obj, u32 k)
{
    B5 buf = gWorldMapMiniAreaElementColorSelectors;
    //DECL
    F *t;
    s32 y;
    u32 c;
    W *w;
    s32 im;
    s32 x;
    //ENDDECL
    if (id == 0) {
        return;
    }
    t = UiElement_FindById(obj + 0x24, 0);
    im = (s32)((u32)id - 1);
    t = UiElement_GetFollowingElement(t, im);
    x = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(id));
    y = Auction_GetAssignedBidder(id);
    if (y == 0x20 || x != 0) {
        if (gAuctionSelectedAreaId == id) {
            c = gWorldMapMiniRuntimeState->b53;
        } else {
            c = gWorldMapMiniRuntimeState->b52;
        }
    } else {
        if (gAuctionSelectedAreaId == id) {
            c = gWorldMapMiniRuntimeState->b51;
        } else {
            c = gWorldMapMiniRuntimeState->b50;
        }
    }
    UiElement_SetColor(t, buf.b[k]);
    UiImage_SetPaletteBank(t, c);
    t = UiElement_GetFollowingElement(UiElement_FindById(obj + 0x24, 0x14), im);
    if (y == 0x20 || x != 0) {
        t->flags |= 0x400000;
        UiImage_SetTextureRectIndex(t, UiImage_GetDescriptorTextureRectIndex(t));
    }
    w = Auction_GetSavedState();
    if (WorldMap_IsAreaEntryEnabled(id) == 0) {
        return;
    }
    if (w->f9c == 0) {
        return;
    }
    if (Auction_TestMappedAssignmentGroupFlag(id) != 0) {
        return;
    }
    t->flags |= 0x400000;
    UiImage_SetTextureRectIndex(t, 0x39);
}
