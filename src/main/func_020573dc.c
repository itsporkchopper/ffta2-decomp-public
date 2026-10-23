#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { Pt x, y; } E;
extern u8 data_021299e8;
extern E data_021299f4[];

void func_020573dc(E *p)
{
u8 n = data_021299e8; E *d; if (n >= 3) return; data_021299e8 = n + 1; data_021299f4[n].x = p->x; d = &data_021299f4[n]; d->y = p->y;
}
