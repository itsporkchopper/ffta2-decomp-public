#include "obj_window.h"
extern s32 Obj_StepWindowTextAndChoiceState(void *textAndChoiceState);
extern void Obj_RequestClose(void *window);
extern void Obj_SetMessageWindowTextVisible(void *window, int visible);
s32 Obj_UpdateMessageWindow(ObjMessageWindow *window)
{
    if (window->base.updateEnabled == 0) return 0;
    switch (window->base.lifecycleState) {
    case 0:
        break;
    case 1:
        window->base.statusCode = 1;
        window->base.transitionDelayTicks--;
        if (window->base.transitionDelayTicks > 0) break;
        switch (window->placementMode) {
        case 0:
        case 2:
            if (window->base.x >= 0) break;
            window->base.x += 0x18;
            if (window->base.x < 0) break;
            window->base.x = 0;
            window->base.lifecycleState = 2;
            window->base.statusCode = 2;
            break;
        case 1:
        case 3:
            if (window->base.x + window->base.width <= 0x100) break;
            window->base.x -= 0x18;
            if (window->base.x + window->base.width > 0x100) break;
            window->base.x = 0x100 - window->base.width;
            window->base.lifecycleState = 2;
            window->base.statusCode = 2;
            break;
        }
        break;
    case 2:
        window->base.statusCode = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)window + 0x274) == 0) break;
        if (window->autoCloseSuppressed != 0) break;
        window->base.transitionDelayTicks = 0;
        Obj_RequestClose(window);
        break;
    case 3:
        window->base.statusCode = 4;
        window->base.transitionDelayTicks--;
        if (window->base.transitionDelayTicks > 0) break;
        Obj_SetMessageWindowTextVisible(window, 0);
        switch (window->placementMode) {
        case 0:
        case 2:
            if (window->base.x + window->base.width <= 0) break;
            window->base.x -= 0x18;
            if (window->base.x + window->base.width > 0) break;
            window->base.x = -window->base.width;
            window->base.statusCode = 5;
            return 1;
        case 1:
        case 3:
            if (window->base.x >= 0x100) break;
            window->base.x += 0x18;
            if (window->base.x < 0x100) break;
            window->base.x = 0x100;
            window->base.statusCode = 5;
            return 1;
        }
        break;
    }
    return 0;
}
