#include "obj_window.h"

extern ObjWindowManager gObjManager;
extern ObjWindow *Obj_FindById(s32 objectId);
extern void Obj_ReleaseMessageWindowResources(ObjWindow *window);
extern void Obj_ReleaseFramedWindowResources(ObjWindow *window);
extern void Obj_ReleaseListResources(ObjWindow *listWindow);
extern void Obj_QueueClearedTransferBuffers(ObjWindow *tileTextObject);
extern void Obj_FreeSubBgCharacterTiles(ObjWindow *tileTextObject, s32 clearBeforeFree);
extern void DList_RemoveAndFree(ObjWindow *n, ObjWindowList *l);
extern void DList_Remove(ObjWindow *n, ObjWindowList *l);
extern void ResourceHeap_Free(s32 heapId, ObjWindow *address);
void Obj_DestroyById(s32 *objectIdInOut)
{
    ObjWindow *object;
    if (*objectIdInOut == -1 || gObjManager.objectList == 0) {
        *objectIdInOut = -1;
        return;
    }
    object = Obj_FindById(*objectIdInOut);
    if (object == 0) return;
    switch (object->kind) {
    case 0:
        Obj_ReleaseMessageWindowResources(object);
        DList_RemoveAndFree(object, gObjManager.objectList);
        break;
    case 1:
        Obj_ReleaseFramedWindowResources(object);
        DList_RemoveAndFree(object, gObjManager.objectList);
        break;
    case 2:
        Obj_ReleaseListResources(object);
        DList_RemoveAndFree(object, gObjManager.objectList);
        break;
    case 3:
        Obj_QueueClearedTransferBuffers(object);
        Obj_FreeSubBgCharacterTiles(object, 1);
        DList_Remove(object, gObjManager.objectList);
        ResourceHeap_Free(4, object);
        break;
    }
    gObjManager.objectList->objectCount--;
    *objectIdInOut = -1;
}
