#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
} Self;

typedef struct {
    u32 w0;
    u32 controlEventId;
    s32 rowIndex;
} Arg;

extern void PartyMenu_ApplyAbilitySlotSelection(Self *, Arg *);

s32 PartyMenu_ProcessAbilitySlotConfirmation(Self *self, s32 windowResult) {
    Arg message;
    UiList *listChild;
    s32 selectedRowIndex;
    if (windowResult != 0) {
        return 0;
    }
    message.controlEventId = 0x8001;
    listChild = self->listChild;
    if (listChild != 0) {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    } else {
        selectedRowIndex = 0;
    }
    message.rowIndex = selectedRowIndex;
    PartyMenu_ApplyAbilitySlotSelection(self, &message);
    return 1;
}
