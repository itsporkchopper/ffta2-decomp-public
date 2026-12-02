#include "types.h"

extern u32 UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleChoiceRequest();
extern void UiObj_SetRect(u32 object, u32 x, u32 y, u32 width, u32 height);

u32 UiWindow_CreateChoiceRequest(u32 requestCreationData)
{
    struct { u32 a; u32 o; u32 c; } s;
    u32 createdObject;
    s.o = requestCreationData;
    createdObject = UiObj_Create(0, 0x104, UiWindow_HandleChoiceRequest, &s);
    UiObj_SetRect(createdObject, 0, 0, 0x100, 0xc0);
    return createdObject;
}
