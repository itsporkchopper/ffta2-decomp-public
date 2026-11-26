#include "types.h"
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad85;
    u8 f86;
    u8 f87;
    u16 f88;
    u8 pad2[0x1d7 - 0x8a];
    u8 f1d7;
    u8 pad3[0x1d8 - 0x1d8];
    u32 stringTable;
    u32 f1dc;
    u8 pad4[0x2f0 - 0x1e0];
    u32 iconSourceData;
    u8 pad5[0x30a - 0x2f4];
    u8 f30a;
    u8 pad6[0x3f8 - 0x30b];
    u32 secondaryIconSourceData;
    u8 pad7[0x404 - 0x3fc];
    u32 previewResourceLoadGroup;
} MenuWidgetContentParametersAccess;
typedef struct {
    u8 a, b, c, pad3;
    u16 d, pad6;
    u32 stringTable, f;
    u8 g, h, pad12[2];
    u32 iconSourceData, secondaryIconSourceData, previewResourceLoadGroup;
} MenuWidgetContentListsInitStorage;
void MenuWidget_CopyContentListsParameters(MenuWidgetContentParametersAccess *window, MenuWidgetContentListsInitStorage *initArgs) {
    window->f84 = initArgs->a;
    window->f86 = initArgs->b;
    window->f87 = initArgs->c;
    window->f88 = initArgs->d;
    window->stringTable = initArgs->stringTable;
    window->f1dc = initArgs->f;
    window->f1d7 = initArgs->g;
    window->f30a = initArgs->h;
    window->secondaryIconSourceData = initArgs->secondaryIconSourceData;
    window->iconSourceData = initArgs->iconSourceData;
    window->previewResourceLoadGroup = initArgs->previewResourceLoadGroup;
}
