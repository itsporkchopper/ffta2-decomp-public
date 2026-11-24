#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G gAuction;
extern void MenuGraphics_ReleaseSubObjPalette(void *, int);
extern void MenuGraphics_ReleaseSprites(void *, int);
extern void Mem_Free(void *);

void Auction_ReleaseAuxGraphics(void)
{
    if (gAuction.p == 0) return;
    MenuGraphics_ReleaseSubObjPalette(gAuction.p + 0x28, 1);
    MenuGraphics_ReleaseSprites(gAuction.p, 1);
    Mem_Free(gAuction.p);
    gAuction.p = 0;
}
