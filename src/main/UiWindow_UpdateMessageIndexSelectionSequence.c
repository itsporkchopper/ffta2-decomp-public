#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 st2;
    u8 b7e;
    u8 pad2[0x45];
    s32 fc4;
    u8 pad3[8];
    s32 fd0;
    s32 fd4;
} O;
extern struct { s32 f0; s32 f4; } gUiWindows;
extern s32 UiWindow_IsRequestComplete(void);
extern void UiWindow_DestroyRequest(s32);
extern void UiWindow_SetChildChoiceRequestCurrentSuppressed(s32);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(O *);

void UiWindow_UpdateMessageIndexSelectionSequence(O *o)
{
    switch (o->st) {
    case 0:
    case 1:
        break;
    case 2:
        if (o->fd0 == 0) return;
        if (UiWindow_IsRequestComplete() == 0) return;
        UiWindow_DestroyRequest(o->fd0);
        o->fd0 = 0;
        if (o->b7e == 0) {
            o->st = 1;
            UiWindow_SetChildChoiceRequestCurrentSuppressed(0);
            return;
        }
        o->fc4 = 0x3c;
        o->st = 3;
        break;
    case 3:
        if (o->fc4 != 0) o->fc4--;
        if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) {
            o->st = 4;
        }
        break;
    case 4:
        if (o->fc4 != 0) o->fc4--;
        if (o->fc4 == 0) {
            o->st = 5;
        }
        break;
    case 5:
        if (gUiWindows.f4 != 0) return;
        if (o->fd4 != 0) {
            o->fd4 = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(o->fd4);
        }
        if (o->fd4 != 0) {
            o->st2 = 2;
            return;
        }
        o->st = 6;
        UiObj_RequestDestroy(o);
        o->st2 = 3;
        break;
    }
}
