#include "types.h"

typedef struct { u8 pad[0x85]; u8 gridLayout; u8 gridVariant; u8 pad2[0x11]; s32 inputBlocked : 1; s32 cellMessageRefreshPending : 1; } NameEntryKeyboardVariantAccess;

extern u8 gNameEntryFirstKeyboardLayoutVariantLimit[];

void NameEntry_SetKeyboardGridVariant(NameEntryKeyboardVariantAccess *keyboard, u32 gridVariant) {
    u32 variantLimit;
    u32 gridLayout = keyboard->gridLayout;
    if (gridLayout >= 3) variantLimit = 0;
    else variantLimit = gNameEntryFirstKeyboardLayoutVariantLimit[gridLayout * 16];
    if (gridVariant >= (u8)variantLimit) return;
    if (gridVariant == keyboard->gridVariant) return;
    keyboard->gridVariant = gridVariant;
    keyboard->cellMessageRefreshPending = 1;
}
