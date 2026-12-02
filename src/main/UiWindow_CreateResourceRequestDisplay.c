#include "types.h"
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiObj_SetRect(void *object, s32 x, s32 y, s32 width, s32 height);
extern void UiWindow_HandleResourceRequestDisplayMessage(void);
void *UiWindow_CreateResourceRequestDisplay(u32 arg)
{
    struct { u32 a; u32 v; u32 c; } s;
    void *createdObject;
    s.v = arg;
    createdObject = UiObj_Create(0, 0xec, UiWindow_HandleResourceRequestDisplayMessage, &s);
    UiObj_SetRect(createdObject, 0, 0, 0x100, 0xc0);
    return createdObject;
}
