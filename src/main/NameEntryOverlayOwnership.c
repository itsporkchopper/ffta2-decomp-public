#include "types.h"

typedef struct {
    s32 ownsOverlay;
    u8 tailStorage[4];
} NameEntryOverlayState;

NameEntryOverlayState gNameEntryOwnsOverlay = {0};

extern char abs_0000000c[];
extern void Overlay_LoadSlot(s32);
extern void NameEntry_Start(s32);

void NameEntry_StartWithOverlay(s32 mode)
{
    if (mode == 1) {
        gNameEntryOwnsOverlay.ownsOverlay = 1;
        Overlay_LoadSlot((s32)abs_0000000c);
    }
    NameEntry_Start(mode);
}

extern s32 NameEntry_IsDone(void);
extern void Overlay_UnloadCurrent(void);

BOOL NameEntry_PollAndReleaseOverlay(void)
{
    if (NameEntry_IsDone() != 0) {
        if (gNameEntryOwnsOverlay.ownsOverlay != 0) {
            Overlay_UnloadCurrent();
            gNameEntryOwnsOverlay.ownsOverlay = 0;
        }
        return 1;
    }
    return 0;
}
