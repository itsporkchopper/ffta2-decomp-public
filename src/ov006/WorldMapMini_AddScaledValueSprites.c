#include "types.h"

extern void WorldMapMini_CreateSpriteEntry(s32, s32, s32, s32, s32);

void WorldMapMini_AddScaledValueSprites(s32 a, s32 b, u8 *p, u32 mode)
{
    s32 x;
    s32 y;
    if (a == 0) {
        return;
    }
    x = a * 0xd8 / 100;
    y = b * 32 + 0x36;
    WorldMapMini_CreateSpriteEntry(7, x + 0x14, y, 0, 1);
    switch (mode) {
    case 0:
        if (p[0x12] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x12], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 1:
        if (p[0x13] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x13], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 2:
        if (p[0x14] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x14], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 3:
        if (p[0x15] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x15], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 4:
        if (p[0x16] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x16], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 5:
        if (p[0x17] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x17], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 6:
        if (p[0x18] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x18], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 7:
        if (p[0x19] != 0) {
            WorldMapMini_CreateSpriteEntry(p[0x19], x + 0x14, y - 10, 0, 1);
        }
        break;
    }
}
