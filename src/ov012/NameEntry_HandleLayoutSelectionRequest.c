#include "types.h"

typedef struct {
    u8 pad[0x86];
    u8 keyboardLayout;
} NameEntryLayoutSelectionAccess;

extern void NameEntry_SetKeyboardLayout(NameEntryLayoutSelectionAccess *, u32);

void NameEntry_HandleLayoutSelectionRequest(NameEntryLayoutSelectionAccess *window, s32 msg, u32 requestedLayout)
{
    if (msg != 0x10000005) return;
    if (requestedLayout == window->keyboardLayout) return;
    NameEntry_SetKeyboardLayout(window, (u8)requestedLayout);
}
