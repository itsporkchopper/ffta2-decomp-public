#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } gHelpWindowMessageFlagNineSourceStorage;
extern u8 gHelpWindowResourceAllocationPointer[];
extern s32 Scene_GetCurrentId(void);
extern void Heap_FreeById(s32 a, void *b);
extern void GraphicsHeap_SetGlyphUploadLinearBuffer(s32 a, s32 b);

void HelpWindow_ReleaseResourceAllocation(void)
{
    if (gHelpWindowMessageFlagNineSourceStorage.h == -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        Heap_FreeById(8, gHelpWindowResourceAllocationPointer);
    } else {
        Heap_FreeById(1, gHelpWindowResourceAllocationPointer);
    }
    gHelpWindowMessageFlagNineSourceStorage.h = -1;
    GraphicsHeap_SetGlyphUploadLinearBuffer(-1, 0);
}
