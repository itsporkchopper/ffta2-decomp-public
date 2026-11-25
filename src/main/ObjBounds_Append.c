#include "types.h"
typedef struct { u16 x, y; } ObjBoundsPoint;
typedef struct { ObjBoundsPoint firstPoint, secondPoint; } ObjBoundsRecord;
extern u8 gObjManager;
extern ObjBoundsRecord data_021299f4[];

void ObjBounds_Append(ObjBoundsRecord *bounds)
{
u8 count = gObjManager; ObjBoundsRecord *storedBounds; if (count >= 3) return; gObjManager = count + 1; data_021299f4[count].firstPoint = bounds->firstPoint; storedBounds = &data_021299f4[count]; storedBounds->secondPoint = bounds->secondPoint;
}
