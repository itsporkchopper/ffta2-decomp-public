#include "types.h"

typedef struct E { s8 a; u8 b; s16 c; s16 d; s16 e; s16 f; } E;
typedef struct G {
    u8 pad0[0x16c];
    u8 *tbl;
    u8 pad1[0x1ac - 0x170];
    s32 cnt;
    E ents[0x30];
} G;
extern G *gAuctionSub;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_DrawSubSprites(s32, void *, s32, s32, s32, s32, s32, s32);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void AuctionSub_DrawSpriteEntries(void)
{
    s32 i;
    SubOam_ClearRange(0, -1);
    if (gAuctionSub->cnt != 0) {
        i = 0;
        goto c;
    b:
        {
            G *g = gAuctionSub;
            E *e = &g->ents[i];
            if (e->a != 0) {
                MenuGraphics_DrawSubSprites(-1, g->tbl + e->e * 8, e->c, e->d, e->b, 0, -1, 0);
            }
            i++;
        }
    c:
        if (i < 0x30) goto b;
    }
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
