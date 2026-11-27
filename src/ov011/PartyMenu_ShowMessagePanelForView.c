#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
} Q;

typedef struct {
    u8 pad0[0x84];
    Q *q;
} Self;

extern void UiTextPanel_Show(s32, s32, s32, s32);

void PartyMenu_ShowMessagePanelForView(Self *self, u32 v, s32 x) {
    if (self->q->hec != v) {
        return;
    }
    UiTextPanel_Show(0, 0x22, x, 1);
}
