#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } gHelpWindowMessageFlagNineSourceStorage;
extern s32 Scene_GetCurrentId(void);
extern s32 Heap_AllocById(s32 a, s32 b);

void HelpWindow_EnsureResourceAllocation(void)
{
    if (gHelpWindowMessageFlagNineSourceStorage.h != -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        gHelpWindowMessageFlagNineSourceStorage.h = Heap_AllocById(8, 0x3200);
    } else {
        gHelpWindowMessageFlagNineSourceStorage.h = Heap_AllocById(1, 0x3200);
    }
}
