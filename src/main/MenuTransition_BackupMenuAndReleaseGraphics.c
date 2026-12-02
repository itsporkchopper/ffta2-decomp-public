#include "menu_graphics_unit_resource.h"
extern struct { u8 pad[0x14]; s32 subDisplayState; u8 pad2[0x38]; void *f50; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void MenuGraphics_ResetStatusTextCache(s32);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSharedSubResources(void);
extern void MenuGraphics_ReleaseCachedResourceCopies(void);
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void ResourceHeap_Free(s32, void *);
void MenuTransition_BackupMenuAndReleaseGraphics(void) {
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 10;
    MenuGraphics_QueueSubBg1TilePairUpdate();
    MenuGraphics_ResetStatusTextCache(0);
    MenuGraphics_ClearStatusTextObject();
    SubOam_ClearRange(0, -1);
    MenuGraphics_QueueSubOam();
    MenuGraphics_ReleaseSharedSubResources();
    MenuGraphics_ReleaseCachedResourceCopies();
    gMenuGraphicsSubDisplayTransitionOffsetX.f50 = Mem_AllocSigned(5, 0x579c);
    MI_CpuCopy8(gMenuGraphicsUnitResourceState, gMenuGraphicsSubDisplayTransitionOffsetX.f50, 0x579c);
    ResourceHeap_Free(4, gMenuGraphicsUnitResourceState);
    gMenuGraphicsUnitResourceState = 0;
}
