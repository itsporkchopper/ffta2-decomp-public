#include "types.h"
#include "ui_list.h"


typedef struct {
    s32 w0;
    s32 controlEventId;
    s32 rowIndex;
} Msg;

extern void PartyMenu_ApplyAbilityCategoryClear(void *, Msg *);

s32 PartyMenu_ProcessAbilityCategoryClearConfirmation(u8 *self, s32 windowResult) {
    Msg message;
    UiList *listChild;
    s32 selectedRowIndex;
    if (windowResult != 0) {
        return 0;
    }
    message.controlEventId = 0x8005;
    listChild = *(UiList **)(self + 0x7c);
    if (listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    }
    message.rowIndex = selectedRowIndex;
    PartyMenu_ApplyAbilityCategoryClear(self, &message);
    return 0;
}
