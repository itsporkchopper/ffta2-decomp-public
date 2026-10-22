#include "types.h"

extern void func_0202bac0(void *o, void *p);
extern s32 data_027e1368;

typedef struct { u8 pad[0x42]; u16 id; u8 kind; } O;
typedef struct { O **tab; } G;
extern G *data_02128b74;
typedef struct { u16 id; s8 kind; } H;

void *func_0202bdd4(u8 *p, s32 n)
{
    u32 id = ((H *)p)->id;
    s32 k = ((H *)p)->kind;
    O *o = (O *)(p + 4);
    o->kind = k;
    o->id = id;
    data_02128b74->tab[id] = o;
    func_0202bac0(o, (u8 *)o + data_027e1368);
    return p + 4 + n;
}
