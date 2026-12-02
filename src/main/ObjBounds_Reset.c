#include "obj_window.h"
#include "obj_bounds_storage.h"
extern ObjWindowManager gObjManager;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void ObjBounds_Reset(void)
{
    gObjManager.boundsCount = 0;
    MI_CpuFill8(gObjBoundsRectangles, 0, sizeof(gObjBoundsRectangles));
}
