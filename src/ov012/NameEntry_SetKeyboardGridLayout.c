#include "types.h"

typedef struct { u8 pad[0x85]; u8 gridLayout; u8 pad2[0x12]; s32 inputBlocked : 1; s32 cellMessageRefreshPending : 1; } NameEntryKeyboardLayoutAccess;

void NameEntry_SetKeyboardGridLayout(NameEntryKeyboardLayoutAccess *keyboard, u32 gridLayout) {
    if (gridLayout >= 3) return;
    if (gridLayout == keyboard->gridLayout) return;
    keyboard->gridLayout = gridLayout;
    keyboard->cellMessageRefreshPending = 1;
}
