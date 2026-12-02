#include "types.h"

typedef struct {
    u8 noVariant;
    u8 values[5];
    u8 reserved[2];
} MenuWidgetDisplayVariantValues;

typedef struct {
    MenuWidgetDisplayVariantValues itemIconTextListTextureRectIndices;
    MenuWidgetDisplayVariantValues itemIconTextListPaletteIndices;
    MenuWidgetDisplayVariantValues entryGridNibbleCodes;
} MenuWidgetItemAndGridVariantRecords;

typedef char MenuWidgetItemAndGridVariantRecordsSizeCheck[(sizeof(MenuWidgetItemAndGridVariantRecords) == 24) ? 1 : -1];

// linker-alias: gMenuWidgetItemIconTextListDisplayVariantTextureRectIndices gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x1 .rodata
// linker-alias: gMenuWidgetItemIconTextListDisplayVariantTextureRectIndicesUnreferencedStorage gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x6 .rodata
// linker-alias: gMenuWidgetItemIconTextListDisplayVariantPaletteIndexBase gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x8 .rodata
// linker-alias: gMenuWidgetItemIconTextListDisplayVariantPaletteIndices gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x9 .rodata
// linker-alias: gMenuWidgetItemIconTextListDisplayVariantPaletteIndicesUnreferencedStorage gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0xe .rodata
// linker-alias: gMenuWidgetEntryDisplayVariantGridNibbleCodeBase gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x10 .rodata
// linker-alias: gMenuWidgetEntryDisplayVariantGridNibbleCodes gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x11 .rodata
// linker-alias: gMenuWidgetEntryDisplayVariantGridNibbleCodesUnreferencedStorage gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase 0x16 .rodata

const MenuWidgetItemAndGridVariantRecords gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase = {
    { 255, { 3, 4, 5, 2, 6 }, { 0, 0 } },
    { 255, { 2, 3, 4, 1, 5 }, { 0, 0 } },
    { 11, { 8, 4, 5, 3, 9 }, { 0, 0 } },
};
