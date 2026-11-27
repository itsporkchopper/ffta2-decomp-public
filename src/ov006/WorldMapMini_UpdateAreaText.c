#include "types.h"

typedef struct B {
    s16 h0, h2;
    u8 pad4[8];
    u32 fc;
    u8 pad10[0x148 - 0x10];
    u32 f148;
    u8 pad14c[8];
    s32 f154;
    u8 pad158[8];
} B;
typedef struct T {
    s16 x, y, w, h;
} T;
typedef struct G {
    u8 pad0[0x54];
    T tab[1];
    u8 pad1[0xfc - 0x5c];
    s16 hfc;
    u8 pad2[0x248 - 0xfe];
    s32 f248, f24c, f250, f254, f258, f25c;
    u8 pad3[0x5d0 - 0x260];
    s32 f5d0, f5d4;
} G;

extern G *gWorldMapMiniRuntimeState;
extern s8 gAuctionSelectedAreaId;
extern void Sound_PlayMenuEffect(s32);
extern void TextObject_DestroyById(s32);
extern void Text_InitMessageInput(u32, void *);
extern s32 Text_GetLineWidth(u32, u32);
extern s16 TextObject_CreateWithGlyphUpload(void *);
extern void *Auction_GetSavedState(void);
extern s32 Auction_GetAssignedBidder(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);

void WorldMapMini_UpdateAreaText(s32 a)
{
    B b;
    G *g;
    T *t;
    s32 w;
    s32 r4;
    s32 base;
    g = gWorldMapMiniRuntimeState;
    if (g->f24c != g->f250) {
        g->f250 = g->f24c;
        if (gWorldMapMiniRuntimeState->f24c != 0) {
            if (a != 0 && gWorldMapMiniRuntimeState->f25c != 0) {
                Sound_PlayMenuEffect(8);
            }
            gWorldMapMiniRuntimeState->f25c = 1;
            if (gWorldMapMiniRuntimeState->hfc != -1) {
                TextObject_DestroyById(gWorldMapMiniRuntimeState->hfc);
            }
            Text_InitMessageInput((u16)(s16)(gWorldMapMiniRuntimeState->f24c + 0xfa0), &b);
            g = gWorldMapMiniRuntimeState;
            t = &g->tab[g->f24c];
            b.f154 = 1;
            w = Text_GetLineWidth(b.fc, b.f148);
            b.h0 = t->x + t->w / 2 - 8;
            if (b.h0 - w / 2 < 1) {
                b.h0 = 1;
                b.f154 = 0;
            }
            if (b.h0 + w > 0x100) {
                b.h0 = 0xff;
                b.f154 = 2;
            }
            b.h2 = t->y + t->h / 2 - 6;
            if (b.h2 < 1) {
                b.h2 = 1;
            } else if (b.h2 > 0xb0) {
                b.h2 = 0xb0;
            }
            gWorldMapMiniRuntimeState->hfc = TextObject_CreateWithGlyphUpload(&b);
        } else {
            if (gWorldMapMiniRuntimeState->hfc != -1) {
                TextObject_DestroyById(gWorldMapMiniRuntimeState->hfc);
                gWorldMapMiniRuntimeState->hfc = -1;
            }
        }
    }
    Auction_GetSavedState();
    r4 = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) r4 = 0x20;
    base = r4 + 0x2f0 + 0xd000;
    g = gWorldMapMiniRuntimeState;
    if (g->f248 == -1) {
        g->f5d4 = base;
        gWorldMapMiniRuntimeState->f5d0 = 1;
        gWorldMapMiniRuntimeState->f248 = 0;
    } else if (g->f254 != gAuctionSelectedAreaId) {
        g->f5d4 = base;
        gWorldMapMiniRuntimeState->f5d0 = 1;
    }
    gWorldMapMiniRuntimeState->f254 = gAuctionSelectedAreaId;
}
