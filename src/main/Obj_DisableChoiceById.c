#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);
extern void Obj_SetChoiceDisabled(ObjListWindow *listWindow, u32 i, s32 disabled);
void Obj_DisableChoiceById(s32 objectId, u32 choiceIndex)
{
    ObjListWindow *listWindow = (ObjListWindow *)Obj_FindById(objectId);
    if (listWindow == 0) return;
    Obj_SetChoiceDisabled(listWindow, choiceIndex, 1);
}
