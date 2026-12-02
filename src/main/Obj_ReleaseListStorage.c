#include "obj_window.h"
extern ObjWindowManager gObjManager;
extern void Obj_DestroyAll(void);
extern void Mem_FreeThunk(void *ptr);
void Obj_ReleaseListStorage(void)
{
    if (gObjManager.objectList != 0) {
        Obj_DestroyAll();
        Mem_FreeThunk(gObjManager.objectList);
        gObjManager.objectList = 0;
    }
    if (gObjManager.currentObject != 0) gObjManager.currentObject = 0;
}
