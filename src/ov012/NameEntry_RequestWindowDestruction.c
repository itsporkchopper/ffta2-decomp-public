#include "types.h"

typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } NameEntryLifecycleAccess;

extern void UiObj_Destroy(NameEntryLifecycleAccess *);

static inline s32 chk(NameEntryLifecycleAccess *child) {
    return child ? child->b3 : 1;
}

void NameEntry_RequestWindowDestruction(NameEntryLifecycleAccess *window) {
    if (window == 0) return;
    if (chk(window) != 0) {
        if (window == 0) return;
        UiObj_Destroy(window);
        return;
    }
    if (window != 0) {
        if (!window->b2) {
            if (!window->b3) {
                window->b0 = 0;
                window->b1 = 1;
                window->b2 = 1;
            }
        }
    }
    window->b4 = 1;
}
