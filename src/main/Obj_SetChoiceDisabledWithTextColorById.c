#include "types.h"
typedef struct ChoiceTextColorObjectPrefixView ChoiceTextColorObjectPrefixView;
typedef struct { ChoiceTextColorObjectPrefixView *head; u16 n; } List;
typedef struct { u32 f0; List *list; ChoiceTextColorObjectPrefixView *cur; } G;
extern G gObjManager;
extern ChoiceTextColorObjectPrefixView *Obj_FindById(s32 objectId);
typedef struct { u32 confirmationDisabled : 1; } ChoiceTextColorConfirmationFlagView;
typedef struct { u8 choiceCount; u8 pad[7]; s16 choiceTextObjectIds[4]; ChoiceTextColorConfirmationFlagView choiceFlags[4]; } ChoiceTextColorStateView;
struct ChoiceTextColorObjectPrefixView { u8 pad0[0xc]; s32 objectKind; u8 pad[0x318 - 0x10]; ChoiceTextColorStateView choiceState; };
extern void TextObject_SetColorById(s32 textObjectId, s32 colorBgr555);
extern void Obj_DisableChoiceById(s32 objectId, u32 choiceIndex);
extern void Obj_EnableChoiceById(s32 objectId, u32 choiceIndex);
void Obj_SetChoiceDisabledWithTextColorById(s32 objectId, u32 choiceIndex, s32 disabled)
{
    ChoiceTextColorObjectPrefixView *object = Obj_FindById(objectId);
    ChoiceTextColorStateView *choiceState;
    u32 choiceCount;
    if (object == 0) return;
    switch (object->objectKind) {
    case 0:
        choiceCount = object->choiceState.choiceCount;
        choiceState = &object->choiceState;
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
        choiceCount = object->choiceState.choiceCount;
        choiceState = &object->choiceState;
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
