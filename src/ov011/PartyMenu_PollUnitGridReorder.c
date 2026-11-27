#include "types.h"

typedef struct {
    u8 pad[0x5a0];
    s32 f0 : 1;
    s32 f1 : 1;
} Self;

extern s32 PartyMenu_ProcessUnitGridReorderInput(void *);
extern void PartyMenu_MoveMapViewForLayout(void *, s32);
extern void UiTextPanel_HideById(s32);

s32 PartyMenu_PollUnitGridReorder(Self *self) {
    switch (PartyMenu_ProcessUnitGridReorderInput(*(void **)((u8 *)self + 0x7c))) {
    case 1:
        self->f0 = 1;
    case 2:
        PartyMenu_MoveMapViewForLayout(*(void **)((u8 *)self + 0x7c), 1);
        UiTextPanel_HideById(0x26);
        self->f1 = 0;
        return 6;
    default:
        return 5;
    }
}
