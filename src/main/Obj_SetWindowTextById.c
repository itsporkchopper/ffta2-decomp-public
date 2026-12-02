#include "obj_window.h"
typedef struct { ObjTextWindow *window; s32 textInputAddress; s32 revealDelayMode; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 touchTextAdvanceDisabled : 1; } FramedWindowTextReplacementSetupView;
extern ObjWindow *Obj_FindById(s32 objectId);
extern void Obj_SetMessageWindowText(ObjTextWindow *window, s32 textInputAddress, s32 revealDelayMode);
extern void Obj_SetFramedWindowText(FramedWindowTextReplacementSetupView *textSetup);
void Obj_SetWindowTextById(s32 objectId, s32 textInputAddress)
{
    FramedWindowTextReplacementSetupView textSetup;
    ObjTextWindow *window = (ObjTextWindow *)Obj_FindById(objectId);
    if (window == 0) return;
    switch (window->base.kind) {
    case 0:
        Obj_SetMessageWindowText(window, textInputAddress, window->text.revealDelayMode);
        break;
    case 1:
        textSetup.window = window;
        textSetup.textInputAddress = textInputAddress;
        textSetup.revealDelayMode = window->text.revealDelayMode;
        textSetup.textAdvanceInputSuppressed = window->text.textAdvanceInputSuppressed;
        textSetup.choiceCancellationDisabled = window->text.choiceCancellationDisabled;
        textSetup.touchTextAdvanceDisabled = window->text.touchTextAdvanceDisabled;
        Obj_SetFramedWindowText(&textSetup);
        break;
    }
}
