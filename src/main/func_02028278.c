#pragma opt_strength_reduction off
#include "types.h"

typedef struct H { u8 pad[0xa0]; u32 fa0; } H;
typedef struct E { u8 cnt; u8 name[0x43]; H *h; } E;
typedef struct O { u8 pad[0xc]; void (*fn)(u32); } O;
extern E data_02128a3c[4];
extern u32 data_0211bf88;
extern s32 FileEntry_IsDone(u32 a);
extern void SndPlayer_UnloadArchive(H *h);
extern void func_0202802c(E *e);

#pragma opt_lifetimes off
void func_02028278(O *o)
{
    s32 i;
    E *e;
    data_0211bf88 = 0;
again:
    o->fn(1);
    i = 0;
    goto t1;
b1:
    e = &data_02128a3c[i];
    if (e->h == 0) goto n1;
    if (e->h->fa0 != 0) {
        if (FileEntry_IsDone(e->h->fa0) == 0) goto n1;
    }
    SndPlayer_UnloadArchive(e->h);
    func_0202802c(e);
n1:
    i++;
t1:
    if (i < 4) goto b1;
    i = 0;
    goto t2;
b2:
    if (data_02128a3c[i].cnt != 0) goto n2;
    i++;
t2:
    if (i < 4) goto b2;
n2:
    if (i != 4) goto again;
    data_0211bf88 = 1;
}
