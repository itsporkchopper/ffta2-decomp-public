#include "types.h"
#include "ui_list.h"


typedef struct {
    u32 w0;
    u16 selectionCode;
    u16 h6;
} Ent;

typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[4];
    void *context;
    u8 pad88[0x218 - 0x88];
    Ent *rows;
} Self;

extern s32 PartyMenu_ProcessHelpWindowRequest(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateUnitFlagSelectionHelp(Self *self, u32 *msg) {
    s32 f = 1;
    UiList *listChild = self->listChild;
    s32 selectedRowIndex;
    Ent *row;
    if (listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    }
    row = self->rows + selectedRowIndex;
    if (msg[1] != 0x8003) {
        f = 0;
    }
    return PartyMenu_ProcessHelpWindowRequest(self->context, row->selectionCode, 0, f, 0);
}
