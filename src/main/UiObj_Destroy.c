#include "ui_object.h"
#include "ui_object_message_template.h"



extern void UiObj_CallHandler(UiObj *object, void *message);
extern void UiObj_ReleaseTreeRecords(UiObj *treeRoot);
extern void UiObj_SetVisible(UiObj *object, s32 visibilityValue);

void UiObj_Destroy(UiObj *object)
{
    UiObjectMessageTemplate destroyMessage;

    if (object == 0) {
        return;
    }
    destroyMessage = gUiObjectDestroyMessageTemplate;
    UiObj_CallHandler(object, &destroyMessage);
    if (object->attached == 0) {
        UiObj_ReleaseTreeRecords(object);
        return;
    }
    UiObj_SetVisible(object, 0);
    object->releasePending = 1;
}
