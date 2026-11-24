#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 h9e;
    u8 pad2[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} A;

typedef struct {
    u8 pad[0x8a];
    u16 itemCount;
    u8 pad2[4];
    u16 *itemIds;
    u8 pad3[0x1e8 - 0x94];
    A *listWidget;
} O;

u32 ItemSelect_GetSelectedItem(O *listPanel)
{
    A *listWidget;
    s32 selectedIndex;

    if (listPanel == 0) return 0;
    listWidget = listPanel->listWidget;
    if (listWidget == 0) return 0;
    if (listPanel->itemCount == 0) return 0xffff;
    if (listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listWidget->h9e * (listWidget->ha6 + listWidget->ha4) + (listWidget->ha8 + listWidget->ha2);
    }
    return listPanel->itemIds[selectedIndex];
}
