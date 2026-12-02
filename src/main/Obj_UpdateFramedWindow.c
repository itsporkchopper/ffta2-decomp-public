#include "obj_window.h"

extern void Obj_SetFramedWindowTextVisible(ObjFramedWindow *window, s32 visible);
extern s32 Obj_StepWindowTextAndChoiceState(void *textState);
extern void Obj_RequestClose(ObjFramedWindow *window);
extern void Obj_SetUpdateEnabled(ObjFramedWindow *object, s32 enabled);
extern void Obj_SetDrawEnabled(ObjFramedWindow *object, s32 enabled);

s32 Obj_UpdateFramedWindow(ObjFramedWindow *window)
{
    if (window->base.updateEnabled == 0) return 0;
    if (window->base.statusCode == 5) return 0;
    switch (window->base.lifecycleState) {
    case 0:
        break;
    case 1:
        window->base.statusCode = 1;
        window->base.transitionDelayTicks -= 1;
        if (window->base.transitionDelayTicks > 0) break;
        switch (window->transitionMode) {
        case 0:
            window->base.lifecycleState = 2;
            window->base.statusCode = 2;
            if (window->showTextOnOpenMode == 1) Obj_SetFramedWindowTextVisible(window, 1);
            break;
        case 1:
            if (window->base.frameScaleFx12 >= 0x1000) break;
            window->base.frameScaleFx12 += 0x300;
            if (window->base.frameScaleFx12 < 0x1000) break;
            window->base.frameScaleFx12 = 0x1000;
            window->base.lifecycleState = 2;
            window->base.statusCode = 2;
            if (window->showTextOnOpenMode == 1) Obj_SetFramedWindowTextVisible(window, 1);
            break;
        }
        break;
    case 2:
        window->base.statusCode = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)window + 0x274) != 0) {
            window->base.transitionDelayTicks = 0;
            Obj_RequestClose(window);
        }
        break;
    case 3:
        window->base.statusCode = 4;
        window->base.transitionDelayTicks -= 1;
        if (window->base.transitionDelayTicks > 0) break;
        Obj_SetFramedWindowTextVisible(window, 0);
        switch (window->transitionMode) {
        case 0:
            Obj_SetUpdateEnabled(window, 0);
            Obj_SetDrawEnabled(window, 0);
            window->base.statusCode = 5;
            break;
        case 1:
            if (window->base.frameScaleFx12 <= 0xd6) break;
            window->base.frameScaleFx12 -= 0x300;
            if (window->base.frameScaleFx12 > 0xd6) break;
            window->base.frameScaleFx12 = 0;
            Obj_SetUpdateEnabled(window, 0);
            Obj_SetDrawEnabled(window, 0);
            window->base.statusCode = 5;
            break;
        }
        break;
    }
    return 0;
}
