#include "types.h"
#pragma opt_propagation off
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void Graphics_FadeToBlack(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern void MenuGraphics_DestroyUpperSubDisplayTextIfValid(void *);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(void *);
extern void MenuGraphics_DestroySubDisplayMessageTextIfValid(void *);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void ResourceHeap_Free(s32, s32);
extern void SubOam_ClearRange(s32, s32);
extern u32 SubOam_GetBuffer(void);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOAM(u32, u32, u32);
extern s32 MenuGraphics_RequestSharedSubDisplayRelease(void);
extern void MenuGraphics_ReleaseCachedResourceCopies(void);
extern void MenuGraphics_ClearUnitStripTextObjects(void);
typedef struct { u32 pad0; s32 bg1TilePairSourceAddress; u32 pad[3]; s32 subDisplayState; u32 pad2[4]; s32 f28; } MenuGraphicsShutdownSubDisplayPrefixView;
extern MenuGraphicsShutdownSubDisplayPrefixView gMenuGraphicsSubDisplayTransitionOffsetX;
typedef struct { u32 pad[18]; s32 shutdownFadeCheckPending; } MenuGraphicsShutdownTextControlPrefixView;
extern MenuGraphicsShutdownTextControlPrefixView gMenuGraphicsLowerSubDisplayTextObjectId;
extern char gMenuGraphicsUpperLabelTextObjectId[];
extern char gMenuGraphicsMessageLineTextObjectId[];
typedef struct { u8 pad[0x1b0]; u32 stripState; } MenuGraphicsShutdownUnitStripPrefixView;
extern MenuGraphicsShutdownUnitStripPrefixView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;

s32 MenuGraphics_PollShutdownAfterFade(void)
{
    s32 bg1TilePairSourceAddress;
    if (Scene_GetCurrentId() == 2) {
        if (Scene_GetSubmode() != 0) {
            if (gMenuGraphicsSubDisplayTransitionOffsetX.f28 == 0) {
                return 1;
            }
        }
    }
    if (gMenuGraphicsLowerSubDisplayTextObjectId.shutdownFadeCheckPending != 0) {
        if (Graphics_GetScreenBlendBrightness(2) <= 0) {
            Graphics_FadeToBlack(2, 0x1e);
        }
        gMenuGraphicsLowerSubDisplayTextObjectId.shutdownFadeCheckPending = 0;
    }
    if (Graphics_IsScreenFadeComplete(2) == 0) return 0;
    MenuGraphics_DestroyUpperSubDisplayTextIfValid(gMenuGraphicsUpperLabelTextObjectId);
    MenuGraphics_DestroyLowerSubDisplayTextIfValid(gMenuGraphicsUpperLabelTextObjectId - 8);
    MenuGraphics_DestroySubDisplayMessageTextIfValid(gMenuGraphicsMessageLineTextObjectId);
    MenuGraphics_QueueSubBg1TilePairUpdate();
    bg1TilePairSourceAddress = gMenuGraphicsSubDisplayTransitionOffsetX.bg1TilePairSourceAddress;
    if (bg1TilePairSourceAddress != 0) {
        ResourceHeap_Free(4, bg1TilePairSourceAddress);
        gMenuGraphicsSubDisplayTransitionOffsetX.bg1TilePairSourceAddress = 0;
    }
    SubOam_ClearRange(0, -1);
    DC_FlushRange(SubOam_GetBuffer(), 0x400);
    GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
    if (MenuGraphics_RequestSharedSubDisplayRelease() == 0) return 0;
    MenuGraphics_ReleaseCachedResourceCopies();
    MenuGraphics_ClearUnitStripTextObjects();
    {
    MenuGraphicsShutdownSubDisplayPrefixView *subDisplayState;
    MenuGraphicsShutdownUnitStripPrefixView *unitStripState;
    MenuGraphicsShutdownTextControlPrefixView *shutdownControl;
    s32 z;
    s32 one;
    z = 0;
    subDisplayState = &gMenuGraphicsSubDisplayTransitionOffsetX;
    unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
    shutdownControl = &gMenuGraphicsLowerSubDisplayTextObjectId;
    one = 1;
    subDisplayState->subDisplayState = z;
    unitStripState->stripState = z;
    shutdownControl->shutdownFadeCheckPending = one;
    return one;
    }
}
