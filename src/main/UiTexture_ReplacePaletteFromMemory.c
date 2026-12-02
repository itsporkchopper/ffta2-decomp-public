#include "types.h"
typedef struct { s32 a; s32 sourceAddress; } UiTexturePaletteEntryView;
typedef struct { u8 pad[0xc]; u16 flags; u16 storageSelector; u8 pad2[0x2c]; UiTexturePaletteEntryView palettes[8]; } UiTexturePaletteOwnerView;
extern void UiTexture_ReleasePaletteAddress(UiTexturePaletteEntryView *, u32);
extern void UiTexture_AllocateAndQueuePaletteUpload(UiTexturePaletteEntryView *, u32, s32);
void UiTexture_ReplacePaletteFromMemory(UiTexturePaletteOwnerView *texture, s32 paletteIndex, s32 paletteSourceAddress, s32 paletteByteCount) {
    UiTexturePaletteEntryView *paletteEntry;
    if (texture == 0) {
        return;
    }
    if (paletteIndex < 0) {
        paletteIndex = 0;
    } else if (paletteIndex > 7) {
        paletteIndex = 7;
    }
    if ((texture->flags & 0x28) != 0 && paletteIndex == 0) {
        return;
    }
    paletteEntry = &texture->palettes[paletteIndex];
    paletteEntry->sourceAddress = paletteSourceAddress;
    UiTexture_ReleasePaletteAddress(paletteEntry, texture->storageSelector);
    UiTexture_AllocateAndQueuePaletteUpload(paletteEntry, texture->storageSelector, paletteByteCount);
}
