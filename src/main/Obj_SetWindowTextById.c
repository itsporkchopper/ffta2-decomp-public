#include "types.h"
typedef struct WindowTextReplacementOwnerPrefixView WindowTextReplacementOwnerPrefixView;
struct WindowTextReplacementOwnerPrefixView {
    u8 p0[0xc]; s32 objectKind;
    u8 p1[0x290 - 0x10]; s32 revealDelayMode;
    u8 p2[0x350 - 0x294];
    u32 : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 : 1; u32 touchTextAdvanceDisabled : 1;
};
typedef struct { WindowTextReplacementOwnerPrefixView *window; s32 textInputAddress; s32 revealDelayMode; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 touchTextAdvanceDisabled : 1; } FramedWindowTextReplacementSetupView;
extern WindowTextReplacementOwnerPrefixView *Obj_FindById(s32 id);
extern void Obj_SetMessageWindowText(WindowTextReplacementOwnerPrefixView *window, s32 textInputAddress, s32 revealDelayMode);
extern void Obj_SetFramedWindowText(FramedWindowTextReplacementSetupView *textSetup);
void Obj_SetWindowTextById(s32 id, s32 textInputAddress)
{
    FramedWindowTextReplacementSetupView textSetup;
    WindowTextReplacementOwnerPrefixView *window = Obj_FindById(id);
    if (window == 0) return;
    switch (window->objectKind) {
    case 0:
        Obj_SetMessageWindowText(window, textInputAddress, window->revealDelayMode);
        break;
    case 1:
        textSetup.window = window;
        textSetup.textInputAddress = textInputAddress;
        textSetup.revealDelayMode = window->revealDelayMode;
        textSetup.textAdvanceInputSuppressed = window->textAdvanceInputSuppressed;
        textSetup.choiceCancellationDisabled = window->choiceCancellationDisabled;
        textSetup.touchTextAdvanceDisabled = window->touchTextAdvanceDisabled;
        Obj_SetFramedWindowText(&textSetup);
        break;
    }
}
