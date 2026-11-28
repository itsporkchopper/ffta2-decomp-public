#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f0 : 5;
    u32 inputDisabled : 1;
    u8 pad2[0x1e8 - 0x84];
    void *listWidget;
} ItemSelectListInputPrefixView;

extern void UiObj_SetHitTestEnabled(void *object, s32 enabled);

void ItemSelect_SetListInputEnabled(ItemSelectListInputPrefixView *listPanel, s32 enabled)
{
    if (listPanel == 0) return;
    listPanel->inputDisabled = enabled == 0;
    UiObj_SetHitTestEnabled(listPanel->listWidget, enabled);
}
