#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x28];
    u32 w28;
    u8 pad2c[0x9a8 - 0x2c];
    u8 v[4];
    u8 pad9ac[0xd91 - 0x9ac];
    s8 c[5];
} H;
typedef struct { u32 a; u32 b; H *d; } G;
extern G gAuction;
typedef struct { u32 w[2]; u32 a : 22; u32 f : 1; } F;
extern s8 gAuctionSelectedAreaId;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);
extern u8 *UiElement_FindById(u8 *, int);
extern void UiElement_SetVisibleWithChildren(u8 *, int);
extern int WorldMap_IsAreaEntryEnabled(int);
extern F *UiElement_GetFollowingElement(u8 *, int);
extern int UiElement_GetAssociatedMatchCount(u8 *);
extern void UiImage_ResetPaletteBank(F *);
extern void UiImage_SetPaletteBank(F *, int);
extern int Auction_GetAssignedBidder(int);


#pragma opt_strength_reduction off
int Auction_HandleAreaAssignmentDisplayMessage(u8 *obj, int *arg)
{
    int k = *arg;
    switch (k) {
    case 1: {
        u8 *r;
        u32 v = gAuction.d->w28;
        if (obj == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(obj + 0x24, v, 1, obj);
        }
        UiObj_SetRect(obj, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 10));
        UiElement_SetVisibleWithChildren(UiElement_FindById(obj + 0x24, 0x14), 0);
        UiObj_SetDrawPriority(obj, 0x64);
        UiObj_ShowTree(obj);
        break;
    }
    case 8: {
        u8 *rv = UiElement_FindById(obj + 0x24, 0);
        int i, flag;
        i = 0;
        goto c1;
b1:
        flag = WorldMap_IsAreaEntryEnabled(i + 1) != 0 ? 1 : 0;
        {
            F *q = UiElement_GetFollowingElement(rv, i);
            UiImage_ResetPaletteBank(q);
            q->f = flag;
        }
        i++;
c1:
        if (i < UiElement_GetAssociatedMatchCount(rv)) goto b1;
        i = 0;
        goto c2;
b2:
        {
            s8 *qq = gAuction.d->c;
            int c = qq[i];
            if (c != 0) {
                F *q = UiElement_GetFollowingElement(rv, c - 1);
                int v;
                if (Auction_GetAssignedBidder(c) == 0x20) {
                    if (gAuctionSelectedAreaId == c) v = gAuction.d->v[3];
                    else v = gAuction.d->v[2];
                } else {
                    if (gAuctionSelectedAreaId == c) v = gAuction.d->v[1];
                    else v = gAuction.d->v[0];
                }
                UiImage_SetPaletteBank(q, v);
            }
        }
        i++;
c2:
        if (i < 5) goto b2;
        break;
    }
    default:
        return Stub_ReturnZero(obj, 0);
    }
    return 0;
}
