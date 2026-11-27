#include "types.h"

typedef struct {
    u8 pad[0x5a0];
    s32 f0 : 1;
    s32 f1 : 1;
} Self;

extern void UiObj_HideTree(void *);

s32 PartyMenu_BeginSelectionWindowExit(Self *self) {
    if (self->f0) {
        return 9;
    }
    UiObj_HideTree(self);
    return 8;
}
