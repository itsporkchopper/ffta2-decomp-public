#include "types.h"
typedef struct {
    u8 pad[0x80];
    u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 inputDisabled : 1;
    u8 pad2[0x3fc - 0x84];
    void *listPanel;
} ItemSelectInputControlPrefixView;
extern void ItemSelect_SetListInputEnabled(void *listPanel, s32 enabled);
void ItemSelect_SetInputEnabled(ItemSelectInputControlPrefixView *selectorWindow, s32 enabled){ if (selectorWindow == 0) return; selectorWindow->inputDisabled = (enabled == 0); ItemSelect_SetListInputEnabled(selectorWindow->listPanel, enabled);}
