#include "types.h"

typedef struct {
    u8 pad0[0xae];
    u16 scrollbarXOffset;
    u8 padb0[0xc4 - 0xb0];
    u32 controlFlags;
} PartyConfiguredListPrefixView;

typedef struct {
    u32 partyMenuContextAddress;
    u16 layoutId;
    u16 listElementId;
    s16 transitionPresetIndex;
    s8 ba;
    s8 bb;
    u32 layoutResourceAddress;
    u32 prepareCallbackAddress;
    u32 cleanupCallbackAddress;
    u32 selectionOrHelpCallbackAddress;
    u32 confirmationCallbackAddress;
    u32 unitCycleRefreshCallbackAddress;
    u32 auxiliaryActionCallbackAddress;
    u32 windowResultCallbackAddress;
    u32 rowDrawCallbackAddress;
} PartyConfiguredWindowParameters;

typedef struct {
    u8 pad0[0x24];
    u8 elementStorage[0x7c - 0x24];
    PartyConfiguredListPrefixView *listChild;
    u16 *layoutHeader;
    u32 partyMenuContextAddress;
    u8 x88[0x1d8 - 0x88];
    u32 prepareCallbackAddress;
    u32 cleanupCallbackAddress;
    u32 selectionOrHelpCallbackAddress;
    u32 confirmationCallbackAddress;
    u32 unitCycleRefreshCallbackAddress;
    u32 auxiliaryActionCallbackAddress;
    u32 windowResultCallbackAddress;
    s32 messageWindowId;
    u8 pad1f8[4];
    u8 b1fc;
    u8 pad1fd[0x21c - 0x1fd];
    s32 pad0f : 19;
    s32 f19 : 1;
} PartyConfiguredWindowAccessView;

extern const u32 gPartyMenuWindowTransitionPresets[];
extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern u16 *UiElements_BuildFromLayout(void *, u32, u16, void *);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern u8 *UiElement_FindById(void *, u16);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiList_SetItemDrawCallback(void *, u32);
extern void UiObj_ConfigureTransitions(void *, u32);

static inline u16 *getr(PartyConfiguredWindowAccessView *self, u32 layoutResourceAddress, u16 layoutId) {
    if (self == 0) {
        return 0;
    }
    return UiElements_BuildFromLayout(self->elementStorage, layoutResourceAddress, layoutId, self);
}

void PartyMenu_InitConfiguredWindow(PartyConfiguredWindowAccessView *self, u32 *creationMessage) {
    PartyConfiguredWindowParameters *windowConfiguration = (PartyConfiguredWindowParameters *)creationMessage[1];
    u16 *layoutHeader;
    self->partyMenuContextAddress = windowConfiguration->partyMenuContextAddress;
    self->prepareCallbackAddress = windowConfiguration->prepareCallbackAddress;
    self->selectionOrHelpCallbackAddress = windowConfiguration->selectionOrHelpCallbackAddress;
    self->confirmationCallbackAddress = windowConfiguration->confirmationCallbackAddress;
    self->cleanupCallbackAddress = windowConfiguration->cleanupCallbackAddress;
    self->unitCycleRefreshCallbackAddress = windowConfiguration->unitCycleRefreshCallbackAddress;
    self->auxiliaryActionCallbackAddress = windowConfiguration->auxiliaryActionCallbackAddress;
    self->windowResultCallbackAddress = windowConfiguration->windowResultCallbackAddress;
    self->f19 = windowConfiguration->bb;
    if (self != 0) {
        UiElements_SetTextBufferSlotBlockCount(self->elementStorage, 0);
    }
    self->messageWindowId = -1;
    self->layoutHeader = getr(self, windowConfiguration->layoutResourceAddress, windowConfiguration->layoutId);
    layoutHeader = self->layoutHeader;
    UiObj_SetRect(self, layoutHeader[2], layoutHeader[3], layoutHeader[4], layoutHeader[5]);
    if (windowConfiguration->listElementId != 0xffff) {
        self->listChild = (PartyConfiguredListPrefixView *)*(u32 *)(UiElement_FindById(self->elementStorage, windowConfiguration->listElementId) + 0x14);
        if (windowConfiguration->listElementId == 0xb) {
            PartyConfiguredListPrefixView *listChild = self->listChild;
            if (listChild != 0) {
                listChild->controlFlags &= ~3;
                listChild->scrollbarXOffset = 4;
            }
        }
        UiList_InitHitRects(self->listChild, self->x88, 0xffff, 0);
        if (windowConfiguration->ba != 0 && self->listChild != 0) {
            self->listChild->controlFlags |= 0x400;
        }
        UiObj_SetHitTestEnabled(self->listChild, 0);
        self->b1fc = 6;
        if (windowConfiguration->rowDrawCallbackAddress != 0) {
            UiList_SetItemDrawCallback(self->listChild, windowConfiguration->rowDrawCallbackAddress);
        }
    }
    UiObj_ConfigureTransitions(self, gPartyMenuWindowTransitionPresets[windowConfiguration->transitionPresetIndex]);
}
