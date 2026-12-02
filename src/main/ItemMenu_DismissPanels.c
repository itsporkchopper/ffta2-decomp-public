#include "types.h"
typedef struct { u32 f0; u32 mode; } G8;
extern struct { u32 f0; u32 f4_unused; G8 *listState; } gItemMenuControlStateStorage;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } C;
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern s32 UiWindow_GetDefaultNumericWindowState(void);
extern void UiWindow_RequestComparisonNumberClose(void);
extern s32 ItemMenu_IsEquipmentCostWindowClosed(void);
extern void UiObj_RequestDestroy(void *object);
extern void UiObj_HideTree(void *treeCursor);
extern void Sound_PlayMenuEffect(s32 effectId);

void ItemMenu_DismissPanels(s32 playSound, s32 destroyPanels, C *task, void *categoryPanel, void *itemListPanel, void *helpPanel, void *auxiliaryPanel)
{
    if (gItemMenuControlStateStorage.listState != 0) {
        if (gItemMenuControlStateStorage.listState->mode != 2) {
            UiWindow_RequestDefaultNumericWindowClose();
            goto c1;
            b1:
            task->yieldCallback(1);
            c1:
            if (UiWindow_GetDefaultNumericWindowState() != 6) goto b1;
        } else {
            UiWindow_RequestComparisonNumberClose();
            goto c2;
            b2:
            task->yieldCallback(1);
            c2:
            if (ItemMenu_IsEquipmentCostWindowClosed() == 0) goto b2;
        }
    }
    if (destroyPanels != 0) {
        UiObj_RequestDestroy(categoryPanel);
        UiObj_RequestDestroy(itemListPanel);
        UiObj_RequestDestroy(helpPanel);
        UiObj_RequestDestroy(auxiliaryPanel);
    } else {
        UiObj_HideTree(categoryPanel);
        UiObj_HideTree(itemListPanel);
        UiObj_HideTree(helpPanel);
        UiObj_HideTree(auxiliaryPanel);
    }
    if (playSound != 0) {
        Sound_PlayMenuEffect(5);
    }
}
