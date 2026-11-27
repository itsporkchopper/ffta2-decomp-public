#include "types.h"

typedef struct {
    u8 a;
    u32 contents;
    u32 layoutHandle;
    u32 parentSelector;
    u32 resourceOwner;
} S;

typedef struct {
    S s;
    u32 x;
    S *arguments;
    u32 y;
} W;

extern s32 ItemSelect_HandleListPanelMessage();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateListPanel(u8 a, u32 contents, u32 layoutHandle, u32 parentSelector, u32 resourceOwner)
{
    W initArgs;

    initArgs.s.a = a;
    initArgs.s.contents = contents;
    initArgs.s.layoutHandle = layoutHandle;
    initArgs.s.parentSelector = parentSelector;
    initArgs.s.resourceOwner = resourceOwner;
    initArgs.arguments = &initArgs.s;
    return UiObj_Create(0, 0x1f0, ItemSelect_HandleListPanelMessage, &initArgs.x);
}
