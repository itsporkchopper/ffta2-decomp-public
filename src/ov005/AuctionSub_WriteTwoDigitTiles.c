#include "types.h"
void AuctionSub_WriteTwoDigitTiles(u16 *tilemap, s32 tileX, s32 tileY, s32 value)
{
    s32 entryIndex;
    s32 tensDigit;
    s32 onesDigit;
    u16 *entries;
    entryIndex = tileX + tileY * 32;
    entries = tilemap + entryIndex;
    tensDigit = value / 10;
    *entries = (tensDigit + 0x2c0) | 0x5000;
    onesDigit = value % 10;
    entries[1] = (onesDigit + 0x2c0) | 0x5000;
    entries[32] = (tensDigit + 0x2e0) | 0x5000;
    entries[33] = (onesDigit + 0x2e0) | 0x5000;
}
