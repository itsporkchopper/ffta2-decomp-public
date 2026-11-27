#include "types.h"
extern u8 gObjManager;
extern u8 gObjBoundsRectangles[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void ObjBounds_Reset(void)
{
    gObjManager = 0;
    MI_CpuFill8(gObjBoundsRectangles, 0, 0x18);
}
