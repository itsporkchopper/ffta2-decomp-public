#include "types.h"

typedef struct {
    u16 itemId;
    u32 layoutHandle;
} S;

typedef struct {
    S s;
    u32 x;
    S *arguments;
    u32 y;
} W;

extern s32 ItemSelect_HandleHelpPanelEvent();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateHelpPanel(u16 itemId, u32 layoutHandle)
{
    W initArgs;

    initArgs.s.itemId = itemId;
    initArgs.s.layoutHandle = layoutHandle;
    initArgs.arguments = &initArgs.s;
    return UiObj_Create(0, 0x88, ItemSelect_HandleHelpPanelEvent, &initArgs.x);
}
