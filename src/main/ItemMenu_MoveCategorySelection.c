#include "types.h"

typedef struct {
    u32 f0;
    s32 mode;
    u8 pad[0xa10 - 8];
    s32 categoryIndex;
    u8 pad2[0x10];
    u8 categoryDisabled[8];
} G;

typedef struct { u32 f0; u32 f4; G *listState; } H;

extern H gItemMenuControlStateStorage;
extern void ItemMenu_SetEquipmentListState(s32);
extern u16 Pad_GetPressed(void);
extern void Sound_PlayMenuEffect(s32);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
void ItemMenu_MoveCategorySelection(s32 movePrevious, s32 tabIndex)
{
    s32 enabledCategories[8];
    s32 selectionChanged;
    s32 currentTabIndex;
    u8 enabledCount;
    G *listState;
    s32 i;
    currentTabIndex = 0;
    enabledCount = 0;
    selectionChanged = 1;
    if (gItemMenuControlStateStorage.listState->mode == 2) ItemMenu_SetEquipmentListState(10);
    i = 0;
    goto cond;
body:
    listState = gItemMenuControlStateStorage.listState;
    if (listState->categoryDisabled[i] == 0) {
        enabledCategories[enabledCount] = i;
        if (i == listState->categoryIndex) currentTabIndex = enabledCount;
        enabledCount++;
    }
    i++;
cond:
    if (i < 8) goto body;
    if (enabledCount <= 1) return;
    if (tabIndex != -1) {
        if (currentTabIndex == tabIndex) {
            selectionChanged = 0;
        } else {
            gItemMenuControlStateStorage.listState->categoryIndex = enabledCategories[tabIndex];
        }
    } else if (movePrevious != 0) {
        if (currentTabIndex != 0) {
            gItemMenuControlStateStorage.listState->categoryIndex = enabledCategories[currentTabIndex - 1];
        } else if ((Pad_GetPressed() & 0x20) == 0) {
            selectionChanged = 0;
        } else {
            gItemMenuControlStateStorage.listState->categoryIndex = enabledCategories[enabledCount - 1];
        }
    } else {
        if (currentTabIndex < enabledCount - 1) {
            gItemMenuControlStateStorage.listState->categoryIndex = enabledCategories[currentTabIndex + 1];
        } else if ((Pad_GetPressed() & 0x10) == 0) {
            selectionChanged = 0;
        } else {
            gItemMenuControlStateStorage.listState->categoryIndex = enabledCategories[0];
        }
    }
    if (selectionChanged == 0) return;
    Sound_PlayMenuEffect(8);
}
