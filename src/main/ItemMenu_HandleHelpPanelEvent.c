#include "types.h"

typedef struct { u32 messageId; } UiObjectMessageAccess;
typedef struct { s16 x; s16 y; } UiTransitionHalfwordPair;
typedef struct { UiTransitionHalfwordPair pairs[4]; } UiTransitionConfigCopy;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } UiLayoutBoundsAccess;

typedef struct {
    u8 pad0[0x24];
    u8 f24[0x80 - 0x24];
    s32 nextPanel;
    u8 f84;
    u8 pad2[0xc8 - 0x85];
    s32 helpTextStorage;
} ItemMenuHelpPanelAccess;

typedef struct { u8 refreshRequested : 1; } ItemMenuRefreshBitAccess;
typedef struct { u32 f0; s32 menuMode; } ItemMenuModeAccess;
typedef struct { u32 f0; u32 layoutResource; ItemMenuModeAccess *listState; } ItemMenuControlAccess;

extern char abs_000023de[];
extern ItemMenuControlAccess gItemMenuControlStateStorage;
extern const UiTransitionConfigCopy gItemMenuHelpPanelTransitionStorage;
extern UiLayoutBoundsAccess *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(ItemMenuHelpPanelAccess *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(ItemMenuHelpPanelAccess *, UiTransitionConfigCopy *);
extern s32 Heap_AllocById(u32, u32);
extern void ItemMenu_ShowHelpNumericWindow(u32, u32);
extern void UiWindow_ShowComparisonNumber(u32, u32);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, s32, u32);
extern void UiTextPanel_HideById(u32);
extern void UiObj_ShowTree(s32);
extern void Heap_FreeById(u32, s32 *);
extern void ItemMenu_UpdateItemHelp(ItemMenuHelpPanelAccess *);
extern s32 Stub_ReturnZero(ItemMenuHelpPanelAccess *, u32);

s32 ItemMenu_HandleHelpPanelEvent(ItemMenuHelpPanelAccess *self, UiObjectMessageAccess *msg)
{
    switch (msg->messageId) {
    case 1: {
        UiLayoutBoundsAccess *layout;
        UiTransitionConfigCopy transitions;
        u32 layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (self == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(self->f24, layoutResource, 5, self);
        }
        UiObj_SetRect(self, layout->x, layout->y, layout->width, layout->height);
        transitions = gItemMenuHelpPanelTransitionStorage;
        UiObj_ConfigureTransitions(self, &transitions);
        self->f84 &= ~2;
        self->helpTextStorage = -1;
        break;
    }
    case 3:
        if (self->helpTextStorage == -1) self->helpTextStorage = Heap_AllocById(1, 0x3200);
        if (gItemMenuControlStateStorage.listState != 0) {
            if (gItemMenuControlStateStorage.listState->menuMode != 2) {
                ItemMenu_ShowHelpNumericWindow(0, -0x4a);
            } else {
                UiWindow_ShowComparisonNumber(0, -0x4a);
            }
            UiTextPanel_SetGroupOffset(0, 0, 0);
            UiTextPanel_SetGroupOffset(2, 0, 0xad);
            UiTextPanel_Show(0, 0x4a, (s32)abs_000023de, 0);
        }
        if (self->nextPanel != 0) UiObj_ShowTree(self->nextPanel);
        ((ItemMenuRefreshBitAccess *)&self->f84)->refreshRequested = 1;
        break;
    case 5:
        self->f84 |= 2;
        break;
    case 8:
        ItemMenu_UpdateItemHelp(self);
        break;
    case 4:
        UiTextPanel_HideById(0x4a);
        self->f84 &= ~2;
        self->f84 &= ~4;
        break;
    case 6:
        if (self->helpTextStorage != -1) {
            Heap_FreeById(1, &self->helpTextStorage);
            self->helpTextStorage = -1;
        }
        UiTextPanel_SetGroupOffset(2, 0, 0);
        self->f84 |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
