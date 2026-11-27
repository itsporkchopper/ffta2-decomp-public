#include "types.h"
extern u8 gObjManager;
extern u8 gObjBoundsRectangles[];
u8 *ObjBounds_GetRectangles(u8 *p)
{
    if (p != 0) *p = gObjManager;
    return gObjBoundsRectangles;
}
