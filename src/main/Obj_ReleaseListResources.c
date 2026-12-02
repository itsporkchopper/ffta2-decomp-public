#include "obj_window.h"

extern void Obj_ClearCurrent(ObjListWindow *object);
extern void Obj_DestroyListTextObjects(ObjListWindow *listWindow);
extern void Heap_FreeById(s32 heapIndex, s32 *address);
extern void Mem_FreeThunk(void *ptr);

#pragma opt_strength_reduction off
void Obj_ReleaseListResources(ObjListWindow *listWindow)
{
    s32 i;
    Obj_ClearCurrent(listWindow);
    Obj_DestroyListTextObjects(listWindow);
    if (listWindow->rowGlyphDestinations == 0) return;
    i = 0;
    goto cond;
body:
    if (listWindow->rowGlyphDestinations[i] != -1) {
        Heap_FreeById(1, &listWindow->rowGlyphDestinations[i]);
    }
    i++;
cond:
    if (i < (listWindow->visibleChoiceRowCount + 2) * 2) goto body;
    Mem_FreeThunk(listWindow->rowGlyphDestinations);
    listWindow->rowGlyphDestinations = 0;
}
