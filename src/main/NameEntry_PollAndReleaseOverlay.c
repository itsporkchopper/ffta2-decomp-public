#include "types.h"

extern s32 gNameEntryOwnsOverlay;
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
