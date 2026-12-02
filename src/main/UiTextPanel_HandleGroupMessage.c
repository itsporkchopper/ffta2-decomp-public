#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    u16 f7c[6];
    u32 pad88;
    s32 childObjects[6];
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    Obj *f14;
} Gl;

typedef struct Arg {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg;

extern Gl gUiWindows;
extern s32 UiTextPanel_HandleMessage(Obj *self, void *msg);

extern void UiObj_SetDrawPriority(Obj *object, s32 drawPriority);
extern s32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, Arg *initMessage);
extern void UiObj_SetRect(Obj *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ShowTree(Obj *treeCursor);
extern void UiObj_Destroy(s32 object);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 UiTextPanel_HandleGroupMessage(Obj *object, s32 *msg)
{
    Arg initMessage;
    s32 i;

    switch (*msg) {
    case 1:
        gUiWindows.f14 = object;
        UiObj_SetDrawPriority(object, 0x5a);
        initMessage.f4 = 0;
        initMessage.f8 = 9;
        object->childObjects[0] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        object->childObjects[1] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        initMessage.f4 = 0;
        initMessage.f8 = 0xb;
        object->childObjects[2] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        initMessage.f4 = 1;
        initMessage.f8 = 0xa;
        object->childObjects[3] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        object->childObjects[4] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        object->childObjects[5] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &initMessage);
        object->f7c[0] = 0;
        object->f7c[1] = 0;
        object->f7c[2] = 0;
        object->f7c[3] = 0;
        object->f7c[4] = 0;
        object->f7c[5] = 0;
        UiObj_SetRect(object, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(object);
        break;
    case 2:
        i = 0;
        goto cond;
    body:
        UiObj_Destroy(object->childObjects[i]);
        object->childObjects[i] = 0;
        i++;
    cond:
        if (i < 6) goto body;
        gUiWindows.f14 = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
