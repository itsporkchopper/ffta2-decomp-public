#include "types.h"
#include "ui_list.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    s8 b8;
    s8 b9;
    s8 ba;
    s8 bb;
    u32 wc;
} Item;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Msg;


typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} PartyMenuContextView;

typedef struct {
    u8 pad0[0x7c];
    UiList *listState;
    u8 pad80[4];
    PartyMenuContextView *context;
    u8 pad88[0x218 - 0x88];
    Item *rowStorage;
} PartyMenuComparisonWindowView;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
    s16 hc;
    u8 pade[2];
} Buf;

extern void MI_CpuFill8(void *, s32, s32);
extern void ItemInfo_SetComparisonStats(void *);
extern s32 HelpWindow_IsClosed(void);
extern void PartyMenu_ProcessHelpWindowRequest(PartyMenuContextView *, s32, void *, s32, s32);

void PartyMenu_UpdateComparisonStatsAndHelp(PartyMenuComparisonWindowView *self, Msg *msg) {
    UiList *listState = self->listState;
    Item *row;
    s32 selectedIndex;
    s32 requestHelp;
    Buf buf;
    if (listState == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listState->columnCount * (listState->scrollRow + listState->cursorRow) + (listState->scrollColumn + listState->cursorColumn);
    }
    row = self->rowStorage + selectedIndex;
    requestHelp = 1;
    MI_CpuFill8(&buf, 0, 0x10);
    buf.h8 = row->b8;
    buf.ha = row->b9;
    buf.hc = row->ba;
    ItemInfo_SetComparisonStats(&buf);
    if (msg->w4 != 0x8003) {
        requestHelp = 0;
    }
    if (self->context->f0) {
        if (HelpWindow_IsClosed() != 0) {
            requestHelp = 1;
        }
    }
    PartyMenu_ProcessHelpWindowRequest(self->context, 6, row, requestHelp, 0);
}
