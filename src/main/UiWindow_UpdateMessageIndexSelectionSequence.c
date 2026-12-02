#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 sequenceState;
    u8 st2;
    u8 b7e;
    u8 pad2[0x45];
    s32 delayFrames;
    u8 pad3[8];
    s32 activeRequest;
    s32 resourceLoadRequest;
} O;
extern struct { s32 f0; s32 childRequestSequenceWindow; } gUiWindows;
extern BOOL UiWindow_IsRequestComplete(u8 *requestAddress);
extern void UiWindow_DestroyRequest(s32);
extern void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(O *);

void UiWindow_UpdateMessageIndexSelectionSequence(O *o)
{
    switch (o->sequenceState) {
    case 0:
    case 1:
        break;
    case 2:
        if (o->activeRequest == 0) return;
        if (UiWindow_IsRequestComplete((u8 *)o->activeRequest) == 0) return;
        UiWindow_DestroyRequest(o->activeRequest);
        o->activeRequest = 0;
        if (o->b7e == 0) {
            o->sequenceState = 1;
            UiWindow_SetChildChoiceRequestCurrentSuppressed(0);
            return;
        }
        o->delayFrames = 0x3c;
        o->sequenceState = 3;
        break;
    case 3:
        if (o->delayFrames != 0) o->delayFrames--;
        if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) {
            o->sequenceState = 4;
        }
        break;
    case 4:
        if (o->delayFrames != 0) o->delayFrames--;
        if (o->delayFrames == 0) {
            o->sequenceState = 5;
        }
        break;
    case 5:
        if (gUiWindows.childRequestSequenceWindow != 0) return;
        if (o->resourceLoadRequest != 0) {
            o->resourceLoadRequest = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(o->resourceLoadRequest);
        }
        if (o->resourceLoadRequest != 0) {
            o->st2 = 2;
            return;
        }
        o->sequenceState = 6;
        UiObj_RequestDestroy(o);
        o->st2 = 3;
        break;
    }
}
