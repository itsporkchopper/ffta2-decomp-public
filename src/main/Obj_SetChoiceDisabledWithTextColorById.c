#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);
extern void TextObject_SetColorById(s32 textObjectId, s32 colorBgr555);
extern void Obj_DisableChoiceById(s32 objectId, u32 choiceIndex);
extern void Obj_EnableChoiceById(s32 objectId, u32 choiceIndex);
void Obj_SetChoiceDisabledWithTextColorById(s32 objectId, u32 choiceIndex, s32 disabled)
{
    ObjTextWindow *object = (ObjTextWindow *)Obj_FindById(objectId);
    ObjWindowChoiceState *choiceState;
    u32 choiceCount;
    if (object == 0) return;
    switch (object->base.kind) {
    case 0:
        choiceCount = object->text.choices.choiceCount;
        choiceState = &object->text.choices;
        if (choiceIndex >= choiceCount) return;
        if (disabled != 0) {
            choiceState->choiceFlags[choiceIndex].confirmationDisabled = 1;
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x4210);
        } else {
            choiceState->choiceFlags[choiceIndex].confirmationDisabled = 0;
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x7fff);
        }
        break;
    case 1:
        choiceCount = object->text.choices.choiceCount;
        choiceState = &object->text.choices;
        if (choiceIndex >= choiceCount) return;
        if (disabled != 0) {
            choiceState->choiceFlags[choiceIndex].confirmationDisabled = 1;
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x4210);
        } else {
            choiceState->choiceFlags[choiceIndex].confirmationDisabled = 0;
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x7fff);
        }
        break;
    case 2:
        if (disabled != 0) Obj_DisableChoiceById(objectId, choiceIndex);
        else Obj_EnableChoiceById(objectId, choiceIndex);
        break;
    }
}
