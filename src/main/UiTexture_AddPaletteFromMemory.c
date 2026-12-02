#include "types.h"
typedef struct { s32 a; s32 sourceAddress; } UiTexturePaletteEntryView;
typedef struct { u8 pad[0xc]; u16 flags; u16 storageSelector; u8 pad2[0x2c]; UiTexturePaletteEntryView palettes[8]; } UiTexturePaletteOwnerView;
extern s32 UiTexture_FindFreePaletteSlot(UiTexturePaletteOwnerView *);
extern void UiTexture_AllocateAndQueuePaletteUpload(UiTexturePaletteEntryView *, u32, s32);
s32 UiTexture_AddPaletteFromMemory(UiTexturePaletteOwnerView *texture, s32 paletteSourceAddress, s32 paletteByteCount) {
    s32 paletteIndex;
    UiTexturePaletteEntryView *palettes;
    UiTexturePaletteEntryView *paletteEntry;
    if (texture == 0) {
        return -1;
    }
    paletteIndex = UiTexture_FindFreePaletteSlot(texture);
    if (paletteIndex < 0) {
        return paletteIndex;
    }
    if ((texture->flags & 0x28) != 0 && paletteIndex == 0) {
        return -1;
    }
    palettes = texture->palettes;
    paletteEntry = &palettes[paletteIndex];
    paletteEntry->sourceAddress = paletteSourceAddress;
    UiTexture_AllocateAndQueuePaletteUpload(paletteEntry, texture->storageSelector, paletteByteCount);
    return paletteIndex;
}
