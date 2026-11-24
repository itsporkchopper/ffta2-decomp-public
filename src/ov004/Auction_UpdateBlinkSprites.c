#include "types.h"

typedef struct { u32 a; u8 *auxGraphics; } G;
extern G gAuction;

typedef struct { s8 active; u8 drawAttribute; s8 toggleCounter; s8 alternateFrame; s16 firstMetadataIndex; s16 secondMetadataIndex; } E;
typedef struct { u8 pad[8]; } T;

extern void SubOam_ClearRange(s32 a, s32 b);
extern void MenuGraphics_DrawSubSprites(s32 a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void Auction_UpdateBlinkSprites(void)
{
    s32 i;
    if (gAuction.auxGraphics == 0) return;
    SubOam_ClearRange(0, -1);
    i = 0;
    goto cond;
body:
    {
        E *blinkSprite = &((E *)(gAuction.auxGraphics + 0x4c))[i];
        if (blinkSprite->active != 0) {
            s16 metadataIndex = blinkSprite->alternateFrame != 0 ? blinkSprite->secondMetadataIndex : blinkSprite->firstMetadataIndex;
            MenuGraphics_DrawSubSprites(-1, *(T **)(gAuction.auxGraphics + 0xc) + metadataIndex, 0x80, 0x60, blinkSprite->drawAttribute, 0, -1, 0);
            if (blinkSprite->toggleCounter < 0x18) blinkSprite->toggleCounter++;
            if (blinkSprite->toggleCounter >= 0x18) {
                blinkSprite->toggleCounter = 0;
                blinkSprite->alternateFrame ^= 1;
            }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
