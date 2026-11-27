#include "types.h"
typedef struct { u8 b0 : 1; } Bit0;

extern u8 *gAuctionSub;
extern struct { s8 value; } gAuctionOutcomeSequencePending;

extern u8 *Auction_GetSavedState(void);
extern s32 SaveData_GetByteVariable(s32);
extern u32 Auction_TestMappedAssignmentGroupFlag(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_DeactivateMatchingSprites(s32);
extern void AuctionSub_DestroyRecordedTextObjects(s32);
extern void AuctionSub_AddDetailValueSprites(void);
extern void AuctionSub_WriteDetailByteTotals(void *);
extern s32 AuctionSub_CreatePositionedText(s32, s32, s32);
extern s32 AuctionSub_CreateTextWithCentering(s32, s32, s32, s32);
extern void AuctionSub_CopyFirstDetailRowTileBits(void *, s32);
extern void AuctionSub_FillDetailRowTiles(void *, s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void AuctionSub_UpdateDetailRowPalettes(s32);
extern void AuctionSub_Write2x3TilePattern(void *, s32, s32, s32);
extern void AuctionSub_Write2x2TilePattern(void *, s32, s32, s32, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, s32);

#define PUSH(r) do { \
    u8 *gg = gAuctionSub; \
    s32 nn = *(s32 *)(gg + 0x3d0); \
    *(volatile s32 *)(gg + 0x3d0) = (s32)(nn + 1u); \
    *(s32 *)(gAuctionSub + 0x390u + nn * 4u) = (r); \
} while (0)

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void AuctionSub_RebuildDetailDisplay(s32 a, s32 b, s32 c)
{
    u8 *g;
    u8 *r5;
    u8 *s0c;
    u32 x8;
    s32 i;
    s32 t;
    s32 v;
    s32 off;
    s32 icon;
    s32 m1;
    s32 w;
    u16 *r8;
    u8 *q;

    q = Auction_GetSavedState();
    x8 = Auction_TestMappedAssignmentGroupFlag(SaveData_GetByteVariable(0x16));
    AuctionSub_DeactivateMatchingSprites(1);
    AuctionSub_DestroyRecordedTextObjects(b);
    g = gAuctionSub;
    r5 = *(u8 **)(g + 0xcc);
    if (a == 0) {
        s0c = g + 0xdc;
    } else {
        AuctionSub_AddDetailValueSprites();
        s0c = gAuctionSub + 0x104;
    }
    r8 = *(u16 **)(s0c + 0x18);
    if (b != 0) AuctionSub_WriteDetailByteTotals(r8);
    if (b != 0) {
        s32 r = AuctionSub_CreatePositionedText(0x3e91, 2, 3);
        PUSH(r);
    }
    if (b != 0) {
        icon = 0;
        v = SaveData_GetByteVariable(0x16);
        switch (v) {
        case 2: icon = 0x3ea3; break;
        case 5: icon = 0x3ea4; break;
        case 9: icon = 0x3ea5; break;
        case 10: icon = 0x3ea6; break;
        case 0x11: icon = 0x3ea7; break;
        }
        if (icon != 0) {
            s32 r = AuctionSub_CreateTextWithCentering(icon, 0, 0, 1);
            PUSH(r);
        }
    }
    if (b != 0) {
        i = 1;
        goto e1;
    d1:
        AuctionSub_CopyFirstDetailRowTileBits(r5, i);
        i++;
    e1:
        if (i < 4) goto d1;
        g = gAuctionSub;
        i = 0;
        goto e2;
    d2:
        if (*(s8 *)(q + *(s32 *)(g + 0x3e8) * 5 + 0x74 + i) == 0) goto e3;
        i++;
    e2:
        if (i < 5) goto d2;
        goto e3;
    d3:
        AuctionSub_FillDetailRowTiles(r5, i);
        i++;
    e3:
        if (i < 4) goto d3;
    }
    w = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = 0;
    if (w == 0) {
        i = 0;
        goto c1;
    b1:
                *(u16 *)((u8 *)r8 + (i + 0xa2) * 2) = (i + 0x210) | 0x5000;
                *(u16 *)((u8 *)r8 + (i + 0xc2) * 2) = (i + 0x230) | 0x5000;
        i++;
    c1:
        if (i < 8) goto b1;
        i = 0;
        goto c2;
    b2:
                *(u16 *)((u8 *)r8 + (i + 0xb1) * 2) = (i + 0x258) | 0x5000;
                *(u16 *)((u8 *)r8 + (i + 0xd1) * 2) = (i + 0x278) | 0x5000;
        i++;
    c2:
        if (i < 8) goto b2;
    } else {
        i = 0;
        goto c3;
    b3:
                *(u16 *)((u8 *)r8 + (i + 0xa2) * 2) = (i + 0x250) | 0x5000;
                *(u16 *)((u8 *)r8 + (i + 0xc2) * 2) = (i + 0x270) | 0x5000;
        i++;
    c3:
        if (i < 8) goto b3;
        i = 0;
        goto c4;
    b4:
                *(u16 *)((u8 *)r8 + (i + 0xb1) * 2) = (i + 0x218) | 0x5000;
                *(u16 *)((u8 *)r8 + (i + 0xd1) * 2) = (i + 0x238) | 0x5000;
        i++;
    c4:
        if (i < 8) goto b4;
    }
    AuctionSub_UpdateDetailRowPalettes(c);
    m1 = -1;
    i = 0;
    goto c5;
b5:
    {
        s32 r;
        v = *(s8 *)(q + *(s32 *)(gAuctionSub + 0x3e8) * 5 + 0x74 + i);
        if (v == 0) goto out5;
        if (w == 0) {
            icon = v + 0xfa0;
            t = 3;
        } else {
            icon = *(u16 *)(q + v * 2 + 0x2c) + 0x2f8 + 0x2800;
            t = 5;
        }
        off = i * 4;
        r = AuctionSub_CreatePositionedText(icon, t, off + 7);
        PUSH(r);
        {
            s32 k = Auction_GetAssignedBidder(v);
            if (k == 0x20 || (w != 0 && x8 == 0)) {
                icon = 0x32e8;
                AuctionSub_Write2x3TilePattern(r8, 0, off + 7, 0);
            } else {
                icon = k + 0x2c8 + 0x3000;
                AuctionSub_Write2x3TilePattern(r8, 0, off + 7, m1);
            }
        }
        if (w != 0) {
            AuctionSub_Write2x3TilePattern(r8, 0, (s32)((u32)i << 2) + 7, 0);
            AuctionSub_Write2x2TilePattern(r8, 3, (s32)((u32)i << 2) + 7, i, *(s8 *)(gAuctionSub + i + 0x154));
        }
        if (a == 0) {
            if (w != 0) {
                icon = 0x3ea2;
                if (gAuctionOutcomeSequencePending.value != 0 && x8 == 0 && (((Bit0 *)(q + 0x9c))->b0)) goto have;
                if (*(s8 *)(gAuctionSub + i + 0x3d4) != 0 && x8 == 0 && (((Bit0 *)(q + 0x9c))->b0)) goto have;
                {
                    s32 k = q[v + 0x14];
                    if ((((Bit0 *)(q + 0x9c))->b0) == 0) k = Auction_GetAssignedBidder(v);
                    if (k == 0x20) icon = 0x32e8;
                    else icon = k + 0x2c8 + 0x3000;
                }
            }
        have:
            r = AuctionSub_CreateTextWithCentering(icon, 0x13, off + 7, 0);
            PUSH(r);
        }
    }
    i++;
c5:
    if (i < 5) goto b5;
out5:
    goto c6;
b6:
    AuctionSub_Write2x3TilePattern(r8, 0, i * 4 + 7, -1);
    i++;
c6:
    if (i < 4) goto b6;
    if (*(s32 *)(s0c + 0x14) == 0) {
        MenuGraphics_QueueSubBgTilemap(s0c, 2);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(s0c, 2);
    }
    if (*(s32 *)(gAuctionSub + 0xc8) == 0) {
        MenuGraphics_QueueSubBgTilemap(gAuctionSub + 0xb4, 0);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(gAuctionSub + 0xb4, 0);
    }
}
