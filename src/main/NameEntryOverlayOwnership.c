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

extern s32 NameEntry_IsDone(void);
extern void Overlay_UnloadCurrent(void);

BOOL NameEntry_PollAndReleaseOverlay(void)
{
    if (NameEntry_IsDone() != 0) {
        if (gNameEntryOwnsOverlay != 0) {
            Overlay_UnloadCurrent();
            gNameEntryOwnsOverlay = 0;
        }
        return 1;
    }
    return 0;
}
