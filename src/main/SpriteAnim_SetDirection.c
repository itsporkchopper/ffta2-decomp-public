#include "types.h"
#pragma opt_common_subs off
#pragma opt_strength_reduction off

typedef struct {
    u8 pad[0x10];
    s32 directionLayerEntries[2][4];
} SpriteAnimDirectionLayersPrefixView;

typedef struct {
    u8 pad[0x40];
    s16 layerCount;
} SpriteAnimLayerCountShiftedAccess;

typedef struct {
    u8 pad[0x143];
    u8 direction;
    u32 animationFlags;
} SpriteAnimDirectionFlagsAccess;



void SpriteAnim_SetDirection(u8 *animation, u32 direction)
{
    u32 invalidPaletteIndex;
    u32 z;
    u32 layerByteOffset;
    s32 animationEntry;
    u32 layerIndex;
    invalidPaletteIndex = 0xff;
    layerIndex = 0;
    z = 0;
    ((SpriteAnimLayerCountShiftedAccess *)(animation + 0x100))->layerCount = 0;
    goto c;
b:
    animationEntry = ((SpriteAnimDirectionLayersPrefixView *)animation)->directionLayerEntries[direction & 1][layerIndex];
    if (animationEntry != -1) {
        if (animationEntry != 0) {
            *(s32 *)(animation + ((SpriteAnimLayerCountShiftedAccess *)(animation + 0x100))->layerCount * 0x44 + 0x30) = animationEntry;
        }
        layerByteOffset = layerIndex * 0x44;
        (animation + layerByteOffset)[0x60] = z;
        (animation + layerByteOffset)[0x61] = z;
        *(u16 *)((animation + layerByteOffset) + 0x62) = z;
        *(u16 *)(animation + 0x66 + layerByteOffset) &= ~8;
        *(u16 *)((animation + layerByteOffset) + 0x64) = z;
        (animation + layerByteOffset)[0x5a] = invalidPaletteIndex;
        *(u16 *)((animation + layerByteOffset) + 0x58) = 0xffff;
        *(s16 *)(animation + 0x140) += 1;
    }
    layerIndex++;
c:
    if (layerIndex < 4) goto b;
    if (((SpriteAnimDirectionFlagsAccess *)animation)->direction == direction) return;
    ((SpriteAnimDirectionFlagsAccess *)animation)->animationFlags &= 0xffffae7f;
    ((SpriteAnimDirectionFlagsAccess *)animation)->direction = direction;
}

