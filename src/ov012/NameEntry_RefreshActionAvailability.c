#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s32 hasTextSlots : 1;
    s32 hasNonBlankSlot : 1;
    u8 pad2[0x1e4 - 0x90];
    void *a;
    u32 pad3[2];
    void *actions;
    void *textSlots;
} NameEntryActionAvailabilityAccess;

extern s32 NameEntry_GetTextSlotCount(void *);
extern s32 NameEntry_HasNonBlankSlot(void *);
extern void NameEntry_SetActionAlternateVisual(void *, u32, u32);

void NameEntry_RefreshActionAvailability(NameEntryActionAvailabilityAccess *window)
{
    if (NameEntry_GetTextSlotCount(window->textSlots) == 0) window->hasTextSlots = 0; else window->hasTextSlots = 1;
    NameEntry_SetActionAlternateVisual(window->actions, 0, !window->hasTextSlots);
    if (NameEntry_HasNonBlankSlot(window->textSlots) != 0) window->hasNonBlankSlot = 1; else window->hasNonBlankSlot = 0;
    NameEntry_SetActionAlternateVisual(window->actions, 1, !window->hasNonBlankSlot);
}
