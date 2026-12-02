#ifndef FFTA2_UI_TEXTURE_CACHE_H
#define FFTA2_UI_TEXTURE_CACHE_H

#include "types.h"

typedef struct {
    u16 initialPaletteByteCount;
    u16 width;
    u16 height;
    u8 format;
    u8 regionCount;
} UiTextureDescriptor;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} UiTextureRegion;

typedef union {
    UiTextureDescriptor descriptor;
    UiTextureRegion raw;
} UiTextureHeader;

typedef struct {
    s32 paletteAddress;
    s32 sourceAddress;
} UiTexturePaletteCacheEntry;

typedef struct {
    UiTextureHeader header;
    UiTextureRegion *fileBuffer;
    u16 flags;
    u16 storageSelector;
    u8 widthExponent;
    u8 heightExponent;
    u16 paletteBankByteSize;
    u8 descriptorState[4];
    void *loadRequest;
    u8 name[0x18];
    u32 pixelSourceAddress;
    s32 pixelAddress;
    UiTexturePaletteCacheEntry palettes[8];
    u32 lastPixelTransferSource;
    s32 lastPixelTransferDestination;
} UiTextureCacheEntry;

typedef struct {
    UiTextureCacheEntry entries[0x18];
    s32 entryCount;
} UiTextureCacheStorage;

extern UiTextureCacheStorage gUiTextureCache;

UiTextureCacheEntry *UiTexture_RequestFaceById(u32 faceTextureId, s32 flag);

#endif
