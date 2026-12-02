#include "ui_object.h"
#include "ui_object_message_template.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;




extern void UiObj_CallHandler(UiObj *object, UiObjectMessageTemplate *message);
extern void UiObj_Destroy(UiObj *object);
extern void UiObj_HideTree(UiObj *object);

void UiObj_RequestDestroy(UiObj *object)
{
    UiObjectMessageTemplate message;

    if (object == 0) {
        return;
    }
    object->destroyRequested = 1;
    if (object->attached == 0 || object->visible == 0) {
        message = gUiObjectRequestDestroyMessageTemplate;
        UiObj_CallHandler(object, &message);
        UiObj_Destroy(object);
        return;
    }
    UiObj_HideTree(object);
}
