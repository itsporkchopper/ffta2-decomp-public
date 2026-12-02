#include "ui_object.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;



typedef struct { u32 a, b, c; } V3;

extern void UiObj_SetVisibilityFlag(UiObj *object, u8 visibilityValue);
extern void UiObj_AttachChild(UiObj *parentNode, UiObj *childNode);

void UiObj_SetVisible(UiObj *object, u8 visibilityValue)
{
    if (object->attached != 0) {
        UiObj_SetVisibilityFlag(object, visibilityValue);
        return;
    }
    object->visible = visibilityValue;
    UiObj_AttachChild(0, object);
}
