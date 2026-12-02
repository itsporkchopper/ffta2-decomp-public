#include "obj_window.h"

extern ObjWindowManager gObjManager;
extern void Obj_ReleaseMessageWindowResources(ObjWindow *window);
extern void Obj_ReleaseFramedWindowResources(ObjWindow *window);
extern void Obj_ReleaseListResources(ObjWindow *listWindow);
extern void Obj_FreeSubBgCharacterTiles(ObjWindow *tileTextObject, s32 flag);
extern void DList_RemoveAndFree(ObjWindow *n, ObjWindowList *l);
extern void DList_Remove(ObjWindow *n, ObjWindowList *l);
extern void ResourceHeap_Free(s32 heapId, ObjWindow *address);
void Obj_DestroyAll(void)
{
    ObjWindow *object;
    ObjWindow *nextObject;
    if (gObjManager.objectList == 0) return;
    object = gObjManager.objectList->head;
    goto cond;
body:
    nextObject = object->next;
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
        Obj_FreeSubBgCharacterTiles(object, 0);
        DList_Remove(object, gObjManager.objectList);
        ResourceHeap_Free(4, object);
        break;
    }
    object = nextObject;
    gObjManager.objectList->objectCount--;
cond:
    if (object != 0) goto body;
}
