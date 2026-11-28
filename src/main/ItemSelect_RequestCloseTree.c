#include "types.h"

typedef struct ItemSelectCloseTreeAccess ItemSelectCloseTreeAccess;
struct ItemSelectCloseTreeAccess {
    u8 pad0[0x7c];
    u8 itemSelectObjectKind;
    u8 pad1[3];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closeRequestLatched : 1;
    s32 closed : 1;
    u8 pad2[1];
    u8 pendingAction;
    u8 pad3[0x3f8 - 0x86];
    ItemSelectCloseTreeAccess *categoryPanel;
    ItemSelectCloseTreeAccess *listPanel;
    ItemSelectCloseTreeAccess *helpPanel;
};

void ItemSelect_RequestCloseTree(ItemSelectCloseTreeAccess *window)
{
    if (window == 0) return;
    if (window->closeRequestLatched) return;
    if (window->closed) return;
    switch (window->itemSelectObjectKind) {
    case 0x13:
        window->pendingAction = 0;
        if (window->categoryPanel != 0) ItemSelect_RequestCloseTree(window->categoryPanel);
        if (window->listPanel != 0) ItemSelect_RequestCloseTree(window->listPanel);
        if (window->helpPanel != 0) ItemSelect_RequestCloseTree(window->helpPanel);
        break;
    case 0x14:
    case 0x15:
        break;
    }
    window->ready = 0;
    window->closeRequested = 1;
    window->closeRequestLatched = 1;
}
