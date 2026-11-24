#include "types.h"

typedef struct W W;
struct W {
    u8 tag;
    u32 layoutHandle;
    u32 pad;
    W *self;
    u32 initialState;
};

extern void UiObj_Create(s32 a, s32 b, void *fn, void *p);
extern void ItemSelect_HandleWindowEvent(void);

void ItemSelect_CreateWindow(u32 layoutHandle, u32 initialState)
{
    W initArgs;
    initArgs.initialState = initialState;
    initArgs.layoutHandle = layoutHandle;
    initArgs.tag = 2;
    initArgs.self = &initArgs;
    UiObj_Create(0, 0x454, ItemSelect_HandleWindowEvent, &initArgs.pad);
}
