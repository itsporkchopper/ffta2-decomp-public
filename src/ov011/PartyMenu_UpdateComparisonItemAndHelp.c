#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 itemId;
    u16 helpSelectionCode;
    u8 pad90[0x94 - 0x90];
} PartyMenuItemRowEntryView;

typedef struct {
    u8 pad0[0x84];
    Q *q;
    u8 pad88[0x5ec - 0x88];
    u16 viewCode;
} PartyMenuContextPrefixView;

typedef struct {
    u8 pad0[0x84];
    PartyMenuContextPrefixView *context;
    u8 pad88[0x218 - 0x88];
    PartyMenuItemRowEntryView *rowStorage;
} PartyMenuWindowPrefixView;

extern void *PartyMenu_GetSelectedEntry(PartyMenuWindowPrefixView *);
extern void ItemInfo_SetComparisonItem(u16);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern s32 PartyMenu_ProcessHelpWindowRequest(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateComparisonItemAndHelp(PartyMenuWindowPrefixView *self, u32 *msg) {
    PartyMenuItemRowEntryView *rowEntry;
    s32 requestHelp;
    PartyMenu_GetSelectedEntry(self);
    rowEntry = &self->rowStorage[msg[2]];
    requestHelp = 1;
    ItemInfo_SetComparisonItem(rowEntry->itemId);
    if (self->context->viewCode == 3 || self->context->viewCode == 0x14) {
        s32 normalBrightness = 1;
        if (rowEntry->itemId == 0) {
            normalBrightness = 0;
        }
        UiTextPanel_SetNormalBrightnessById(0x22, normalBrightness);
    }
    if (msg[1] != 0x8003) {
        requestHelp = 0;
    }
    if (((Q *)self->context)->f0) {
        if (HelpWindow_IsClosed() != 0) {
            requestHelp = 1;
        }
    }
    return PartyMenu_ProcessHelpWindowRequest(self->context, rowEntry->helpSelectionCode, 0, requestHelp, 0);
}
