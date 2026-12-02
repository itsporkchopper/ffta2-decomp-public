#include "obj_window.h"
#include "obj_bounds_storage.h"
extern ObjWindowManager gObjManager;

void ObjBounds_Append(ObjBoundsRecord *bounds)
{
u8 count = gObjManager.boundsCount; ObjBoundsRecord *storedBounds; if (count >= 3) return; gObjManager.boundsCount = count + 1; gObjBoundsRectangles[count].firstPoint = bounds->firstPoint; storedBounds = &gObjBoundsRectangles[count]; storedBounds->secondPoint = bounds->secondPoint;
}
