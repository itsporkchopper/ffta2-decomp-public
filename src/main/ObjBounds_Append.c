#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { Pt x, y; } E;
extern u8 gObjManager;
extern E data_021299f4[];

void ObjBounds_Append(E *p)
{
u8 n = gObjManager; E *d; if (n >= 3) return; gObjManager = n + 1; data_021299f4[n].x = p->x; d = &data_021299f4[n]; d->y = p->y;
}
