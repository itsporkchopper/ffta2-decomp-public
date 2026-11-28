#include "types.h"

typedef struct {
    u32 labelTextAddress;
    u16 unitTypeId;
    u16 h6;
    u32 w8;
    u32 learningPercent : 8;
    u32 learningComplete : 1;
    s32 selectionEnabled : 1;
    u32 isCurrentUnitType : 1;
    u32 learningProgressEnabled : 1;
    s32 currentTypeLearningRequirementsMet : 1;
    s32 equipmentCheckFailed : 1;
    u32 nameHiddenBySaveFlag : 1;
    u32 f15 : 1;
    u32 f16 : 1;
    s32 resetTypeOption : 1;
    u32 rest : 14;
} PartyMenuUnitTypeChoiceRowView;

typedef struct {
    u32 w0;
    u32 w4;
    u32 rowIndex;
} PartyMenuUnitTypeSelectionEvent;

typedef struct {
    u16 returnViewCode;
    u8 b602;
    u8 savedTaskState;
    u8 pad604[9];
    u8 selectedUnitType;
    u8 pad60e[5];
    s8 messageStackCursor;
    u16 pendingMessageIds[3];
} PartyMenuUnitTypeRequestTailView;

typedef struct {
    u8 pad0[0x600];
    PartyMenuUnitTypeRequestTailView t;
} PartyMenuUnitTypeRequestContextPrefixView;

typedef struct {
    u8 pad0[0x84];
    PartyMenuUnitTypeRequestContextPrefixView *menuContext;
    u8 pad88[0x218 - 0x88];
    PartyMenuUnitTypeChoiceRowView *rows;
} PartyMenuUnitTypeSelectionWindowPrefixView;

extern void HelpWindow_RequestClose(void);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuUnitTypeSelectionWindowPrefixView *);

s32 PartyMenu_ProcessUnitTypeSelection(PartyMenuUnitTypeSelectionWindowPrefixView *window, PartyMenuUnitTypeSelectionEvent *selectionEvent) {
    PartyMenuUnitTypeChoiceRowView *row = window->rows + selectionEvent->rowIndex;
    if (row->selectionEnabled) {
    HelpWindow_RequestClose();
    window->menuContext->t.returnViewCode = 6;
    window->menuContext->t.messageStackCursor = 0;
    window->menuContext->t.pendingMessageIds[0] = 0xffff;
    window->menuContext->t.pendingMessageIds[1] = 0xffff;
    window->menuContext->t.pendingMessageIds[2] = 0xffff;
    window->menuContext->t.savedTaskState = 0x25;
    if (!row->currentTypeLearningRequirementsMet && !row->resetTypeOption) {
        window->menuContext->t.pendingMessageIds[window->menuContext->t.messageStackCursor] = 0xcb29;
        window->menuContext->t.messageStackCursor = window->menuContext->t.messageStackCursor + 1;
        window->menuContext->t.savedTaskState = 0x17;
    }
    if (row->equipmentCheckFailed) {
        window->menuContext->t.pendingMessageIds[window->menuContext->t.messageStackCursor] = 0xcb2f;
        window->menuContext->t.messageStackCursor = window->menuContext->t.messageStackCursor + 1;
        window->menuContext->t.savedTaskState = 0x17;
    }
    if (row->resetTypeOption) {
        window->menuContext->t.pendingMessageIds[window->menuContext->t.messageStackCursor] = 0xcba1;
        window->menuContext->t.messageStackCursor = window->menuContext->t.messageStackCursor + 1;
        window->menuContext->t.savedTaskState = 0x17;
    }
    window->menuContext->t.selectedUnitType = row->unitTypeId;
    PartyMenu_BeginLinkedWindowHide(window);
    return 0;
    }
    return 1;
}
