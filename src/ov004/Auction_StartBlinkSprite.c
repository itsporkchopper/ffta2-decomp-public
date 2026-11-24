#include "types.h"

typedef struct { s8 active; u8 drawAttribute; s8 toggleCounter; s8 alternateFrame; s16 firstMetadataIndex; s16 secondMetadataIndex; } E;
extern E *Auction_FindFreeBlinkSprite(void);

void Auction_StartBlinkSprite(s16 firstMetadataIndex, s16 secondMetadataIndex, u8 drawAttribute)
{
    E *blinkSprite = Auction_FindFreeBlinkSprite();
    blinkSprite->active = 1;
    blinkSprite->firstMetadataIndex = firstMetadataIndex;
    blinkSprite->secondMetadataIndex = secondMetadataIndex;
    blinkSprite->toggleCounter = 0;
    blinkSprite->alternateFrame = 0;
    blinkSprite->drawAttribute = drawAttribute;
}
