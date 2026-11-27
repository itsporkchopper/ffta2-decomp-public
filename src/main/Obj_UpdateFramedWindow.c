#include "types.h"

typedef struct FramedWindowLifecyclePrefixView {
    u8 pad0[0x194];
    s16 transitionCountdown;
    u8 pad196[0x1a0 - 0x196];
    s32 windowLifecycleState;
    s32 windowStatus;
    s32 transitionScaleFx12;
    u8 pad1ac[0x270 - 0x1ac];
    u32 pad_b : 1;
    u32 updateEnabled : 1;
    u8 pad274[0x380 - 0x274];
    s32 transitionMode;
    s32 showTextOnOpenMode;
} FramedWindowLifecyclePrefixView;
extern void Obj_SetFramedWindowTextVisible(FramedWindowLifecyclePrefixView *window, s32 visible);
extern s32 Obj_StepWindowTextAndChoiceState(void *textState);
extern void Obj_RequestClose(FramedWindowLifecyclePrefixView *window);
extern void Obj_SetUpdateEnabled(FramedWindowLifecyclePrefixView *object, s32 enabled);
extern void Obj_SetDrawEnabled(FramedWindowLifecyclePrefixView *object, s32 enabled);

s32 Obj_UpdateFramedWindow(FramedWindowLifecyclePrefixView *window)
{
    if (window->updateEnabled == 0) return 0;
    if (window->windowStatus == 5) return 0;
    switch (window->windowLifecycleState) {
    case 0:
        break;
    case 1:
        window->windowStatus = 1;
        window->transitionCountdown -= 1;
        if (window->transitionCountdown > 0) break;
        switch (window->transitionMode) {
        case 0:
            window->windowLifecycleState = 2;
            window->windowStatus = 2;
            if (window->showTextOnOpenMode == 1) Obj_SetFramedWindowTextVisible(window, 1);
            break;
        case 1:
            if (window->transitionScaleFx12 >= 0x1000) break;
            window->transitionScaleFx12 += 0x300;
            if (window->transitionScaleFx12 < 0x1000) break;
            window->transitionScaleFx12 = 0x1000;
            window->windowLifecycleState = 2;
            window->windowStatus = 2;
            if (window->showTextOnOpenMode == 1) Obj_SetFramedWindowTextVisible(window, 1);
            break;
        }
        break;
    case 2:
        window->windowStatus = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)window + 0x274) != 0) {
            window->transitionCountdown = 0;
            Obj_RequestClose(window);
        }
        break;
    case 3:
        window->windowStatus = 4;
        window->transitionCountdown -= 1;
        if (window->transitionCountdown > 0) break;
        Obj_SetFramedWindowTextVisible(window, 0);
        switch (window->transitionMode) {
        case 0:
            Obj_SetUpdateEnabled(window, 0);
            Obj_SetDrawEnabled(window, 0);
            window->windowStatus = 5;
            break;
        case 1:
            if (window->transitionScaleFx12 <= 0xd6) break;
            window->transitionScaleFx12 -= 0x300;
            if (window->transitionScaleFx12 > 0xd6) break;
            window->transitionScaleFx12 = 0;
            Obj_SetUpdateEnabled(window, 0);
            Obj_SetDrawEnabled(window, 0);
            window->windowStatus = 5;
            break;
        }
        break;
    }
    return 0;
}
