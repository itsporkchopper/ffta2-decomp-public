#include "types.h"

typedef struct F {
    u8 pad0[8];
    u32 flags;
} F;

typedef struct W {
    u8 pad[0x9c];
    u8 f9c : 1;
} W;

extern F *UiElement_FindById(void *, u32);
extern F *UiElement_GetFollowingElement(void *, s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern W *Auction_GetSavedState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);

void WorldMapMini_UpdateAreaIndicatorVisuals(s32 id, u8 *obj)
{
    F *t;
    s32 x;
    s32 y;
    W *w;
    if (id == 0) {
        return;
    }
    x = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(id));
    y = Auction_GetAssignedBidder(id);
    t = UiElement_GetFollowingElement(UiElement_FindById(obj + 0x24, 0x14), id - 1);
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
