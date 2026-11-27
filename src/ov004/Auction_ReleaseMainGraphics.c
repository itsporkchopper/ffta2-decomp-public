#include "types.h"
extern u8 *gAuction;
extern void Obj_DestroyById(void *p);
extern s32 Auction_GetBidderListCount(void);
extern void MenuGraphics_ReleaseSubBgPalette(u8 *p, u32 a);
extern void MenuGraphics_ReleaseSubBgCharacters(u8 *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubBgTilemap(u8 *p, u32 a, u32 b);
extern void Mem_Free(u8 *p);
#pragma opt_strength_reduction off
void Auction_ReleaseMainGraphics(void) {
    s32 i = 0;
    goto cond;
body:
    Obj_DestroyById(gAuction + 0x98 + i * 4);
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
    if (*(s32 *)(gAuction + 0xb0) != -1) {
        Obj_DestroyById(gAuction + 0xb0);
    }
    MenuGraphics_ReleaseSubBgPalette(gAuction, 1);
    MenuGraphics_ReleaseSubBgCharacters(gAuction + 0x24, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gAuction + 0x48, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gAuction + 0x70, 2, 1);
    Mem_Free(gAuction);
    gAuction = 0;
}
