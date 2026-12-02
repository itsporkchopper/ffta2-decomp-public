#include "ui_object.h"



extern s32 UiObj_PollVisibilityTransition(UiObj *object);
extern void UiObj_Destroy(UiObj *object);
extern void UiObj_SetVisibilityFlag(UiObj *object, s32 visibilityValue);

s32 UiObj_CompleteHideTransition(UiObj *object)
{
    if (UiObj_PollVisibilityTransition(object) != 0 && object->transitionState == 1) {
        if (((((UiObj *)object)->flagsWord << 26) >> 31) != 0) {
            UiObj_Destroy(object);
            return 1;
        }
        UiObj_SetVisibilityFlag(object, 0);
    }
    return 0;
}
