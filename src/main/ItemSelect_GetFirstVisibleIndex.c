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
    u8 pad[0x1e8];
    A *listWidget;
} O;

s32 ItemSelect_GetFirstVisibleIndex(O *listPanel)
{
    A *listWidget;

    if (listPanel == 0) return 0;
    listWidget = listPanel->listWidget;
    if (listWidget == 0) return 0;
    if (listWidget == 0) return 0;
    return listWidget->h9e * listWidget->ha6 + (listWidget->ha8 + listWidget->ha2);
}
