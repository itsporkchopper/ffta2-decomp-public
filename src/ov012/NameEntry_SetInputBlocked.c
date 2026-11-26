#include "types.h"

typedef struct { u8 pad[0x98]; u32 inputBlocked : 1; } NameEntryKeyboardInputAccess;
typedef struct { u8 pad[0x8c]; u32 inputBlocked : 1; } NameEntryChildInputAccess;
typedef struct { u8 pad[0x1e4]; NameEntryKeyboardInputAccess *keyboard; u32 pad2; NameEntryChildInputAccess *layoutSelector; void *actions; NameEntryChildInputAccess *textSlots; } NameEntryInputChildrenAccess;

extern void NameEntry_SetActionInputBlocked(void *, u32);

void NameEntry_SetInputBlocked(NameEntryInputChildrenAccess *window, u32 blocked)
{
    if (window->keyboard != 0) {
        window->keyboard->inputBlocked = blocked;
    }
    if (window->layoutSelector != 0) {
        window->layoutSelector->inputBlocked = blocked;
    }
    if (window->actions != 0) {
        NameEntry_SetActionInputBlocked(window->actions, blocked);
    }
    if (window->textSlots != 0) {
        window->textSlots->inputBlocked = blocked;
    }
}
