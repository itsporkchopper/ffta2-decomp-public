#include "types.h"
typedef struct {
    u8 p0[0x10]; s16 windowX; u8 p1[2]; u16 windowWidthPixels; u8 p2[0x17e]; s16 transitionDelayTicks; u8 p3[10]; s32 messageWindowState; s32 windowStatusCode;
    u8 p4[0xc8]; u32 b0 : 1; u32 updateEnabled : 1; u8 p5[0xe8]; s32 placementMode; u8 p6[4]; u32 f364_0 : 1;
} MessageWindowUpdateView;
extern s32 Obj_StepWindowTextAndChoiceState(void *textAndChoiceState);
extern void Obj_RequestClose(void *window);
extern void Obj_SetMessageWindowTextVisible(void *window, int visible);
s32 Obj_UpdateMessageWindow(MessageWindowUpdateView *window)
{
    if (window->updateEnabled == 0) return 0;
    switch (window->messageWindowState) {
    case 0:
        break;
    case 1:
        window->windowStatusCode = 1;
        window->transitionDelayTicks--;
        if (window->transitionDelayTicks > 0) break;
        switch (window->placementMode) {
        case 0:
        case 2:
            if (window->windowX >= 0) break;
            window->windowX += 0x18;
            if (window->windowX < 0) break;
            window->windowX = 0;
            window->messageWindowState = 2;
            window->windowStatusCode = 2;
            break;
        case 1:
        case 3:
            if (window->windowX + window->windowWidthPixels <= 0x100) break;
            window->windowX -= 0x18;
            if (window->windowX + window->windowWidthPixels > 0x100) break;
            window->windowX = 0x100 - window->windowWidthPixels;
            window->messageWindowState = 2;
            window->windowStatusCode = 2;
            break;
        }
        break;
    case 2:
        window->windowStatusCode = 3;
        if (Obj_StepWindowTextAndChoiceState((u8 *)window + 0x274) == 0) break;
        if (window->f364_0 != 0) break;
        window->transitionDelayTicks = 0;
        Obj_RequestClose(window);
        break;
    case 3:
        window->windowStatusCode = 4;
        window->transitionDelayTicks--;
        if (window->transitionDelayTicks > 0) break;
        Obj_SetMessageWindowTextVisible(window, 0);
        switch (window->placementMode) {
        case 0:
        case 2:
            if (window->windowX + window->windowWidthPixels <= 0) break;
            window->windowX -= 0x18;
            if (window->windowX + window->windowWidthPixels > 0) break;
            window->windowX = -window->windowWidthPixels;
            window->windowStatusCode = 5;
            return 1;
        case 1:
        case 3:
            if (window->windowX >= 0x100) break;
            window->windowX += 0x18;
            if (window->windowX < 0x100) break;
            window->windowX = 0x100;
            window->windowStatusCode = 5;
            return 1;
        }
        break;
    }
    return 0;
}
