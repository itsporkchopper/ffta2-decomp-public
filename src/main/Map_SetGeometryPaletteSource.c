#include "types.h"

extern const u32 data_0211a29c[];

typedef struct { u8 pad[0x2c]; u32 a; u32 b; } O;
typedef struct { u8 m; u8 p; u16 n; } I;

void Map_SetGeometryPaletteSource(O *o, I *i, u32 base)
{
    if (o != 0) {
        o->a = data_0211a29c[i->m];
        o->b = base + i->n;
        return;
    }
    {
        u32 k = data_0211a29c[i->m];
        u32 sh = 4 - (k == 2);
        *(vu32 *)0x40004ac = (base + i->n) >> sh;
    }
}
