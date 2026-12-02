#ifndef FFTA2_GX_VRAM_LOAD_STATE_H
#define FFTA2_GX_VRAM_LOAD_STATE_H

#include "types.h"

typedef struct {
    u32 subBgExtPaletteBank;
    u32 objExtPaletteBase;
    u32 objExtPaletteBank;
    u32 bgExtPaletteBankOffset;
    u32 bgExtPaletteBase;
    u32 bgExtPaletteBank;
    u32 subObjExtPaletteBank;
} GxExtendedPaletteLoadState;

typedef struct {
    u32 clearImageBank;
    u32 firstBankBase;
    u32 texturePaletteBase;
    u32 texturePaletteBank;
    u32 clearImageBase;
    u32 textureBank;
    u32 secondBankBase;
    u32 firstBlockByteCount;
} GxTextureLoadState;

extern GxExtendedPaletteLoadState gGxExtendedPaletteLoadState;
extern GxTextureLoadState gGxTextureLoadState;

typedef char GxExtendedPaletteLoadStateSizeCheck[(sizeof(GxExtendedPaletteLoadState) == 0x1c) ? 1 : -1];
typedef char GxTextureLoadStateSizeCheck[(sizeof(GxTextureLoadState) == 0x20) ? 1 : -1];

#endif
