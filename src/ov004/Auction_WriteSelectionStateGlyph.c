#include "types.h"

typedef struct { u8 pad0[0x972]; s8 sel; u8 pad1[0x8d98-0x973]; s8 tbl[16]; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G gAuction;
extern void SaveData_GetByteVariable(s32);
extern void Auction_GetAssignmentGroupIndex(void);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(void);
extern void Auction_WriteFourTileGlyph(s32, s32, s32, s32, s32);

void Auction_WriteSelectionStateGlyph(void)
{
    SaveData_GetByteVariable(0x16);
    Auction_GetAssignmentGroupIndex();
    if (Auction_GetAssignmentGroupFlagMaskOne() == 0) return;
    {
        G *g = &gAuction;
        D *d = g->d;
        s32 k = d->sel;
        Auction_WriteFourTileGlyph(*(s32 *)(g->p + 0x88), 0, 3, k, d->tbl[k]);
    }
}
