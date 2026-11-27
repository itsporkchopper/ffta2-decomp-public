#include "types.h"
typedef struct { u16 x, y; } ObjBoundsPoint;
typedef struct { ObjBoundsPoint firstPoint, secondPoint; } ObjBoundsRecord;
extern u8 gObjManager;
extern ObjBoundsRecord gObjBoundsRectangles[];

void ObjBounds_Append(ObjBoundsRecord *bounds)
{
u8 count = gObjManager; ObjBoundsRecord *storedBounds; if (count >= 3) return; gObjManager = count + 1; gObjBoundsRectangles[count].firstPoint = bounds->firstPoint; storedBounds = &gObjBoundsRectangles[count]; storedBounds->secondPoint = bounds->secondPoint;
}
