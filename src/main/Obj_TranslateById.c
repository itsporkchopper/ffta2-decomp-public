#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_TranslateMessageWindow(ObjWindow *window, s32 deltaX, s32 deltaY);
extern void Obj_TranslateFramedWindow(ObjWindow *window, s32 deltaX, s32 deltaY);
extern void Obj_TranslateListWindow(ObjWindow *listWindow, s32 deltaX, s32 deltaY);
void Obj_TranslateById(s32 objectId, s32 deltaX, s32 deltaY)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    switch (object->kind) {
    case 0: Obj_TranslateMessageWindow(object, deltaX, deltaY); break;
    case 1: Obj_TranslateFramedWindow(object, deltaX, deltaY); break;
    case 2: Obj_TranslateListWindow(object, deltaX, deltaY); break;
    case 3: break;
    }
}
