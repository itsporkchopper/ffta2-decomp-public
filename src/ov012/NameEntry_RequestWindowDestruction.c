#include "name_entry.h"

extern void UiObj_Destroy(NameEntryWindowHeader *);

static inline s32 chk(NameEntryWindowHeader *child) {
    return child ? child->lifecycle.closed : 1;
}

void NameEntry_RequestWindowDestruction(NameEntryWindowHeader *window) {
    if (window == 0) return;
    if (chk(window) != 0) {
        if (window == 0) return;
        UiObj_Destroy(window);
        return;
    }
    if (window != 0) {
        if (!window->lifecycle.closing) {
            if (!window->lifecycle.closed) {
                window->lifecycle.ready = 0;
                window->lifecycle.closeRequested = 1;
                window->lifecycle.closing = 1;
            }
        }
    }
    window->lifecycle.destroyWhenClosed = 1;
}
