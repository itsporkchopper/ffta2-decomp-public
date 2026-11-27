#include "types.h"

typedef struct {
    u8 a;
    u32 categoryTable;
    u32 layoutHandle;
} S;

typedef struct {
    S s;
    u32 x;
    S *arguments;
    u32 y;
} W;

extern s32 ItemSelect_HandleCategoryPanelMessage();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateCategoryPanel(u8 a, u32 categoryTable, u32 layoutHandle)
{
    W initArgs;

    initArgs.s.a = a;
    initArgs.s.categoryTable = categoryTable;
    initArgs.s.layoutHandle = layoutHandle;
    initArgs.arguments = &initArgs.s;
    return UiObj_Create(0, 0x1d4, ItemSelect_HandleCategoryPanelMessage, &initArgs.x);
}
