#include "types.h"

extern char abs_0000000c[];
extern s32 gNameEntryOwnsOverlay;
extern void Overlay_LoadSlot(s32);
extern void NameEntry_Start(s32);

void NameEntry_StartWithOverlay(s32 mode)
{
    if (mode == 1) {
        gNameEntryOwnsOverlay = 1;
        Overlay_LoadSlot((s32)abs_0000000c);
    }
    NameEntry_Start(mode);
}
