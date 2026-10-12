#include "types.h"

typedef struct { s16 a; u8 pad[0xe]; u32 h; } O;
typedef struct { u8 pad[0x204]; O *p[16]; u8 st[16]; } G;
extern G *data_ov003_0213f0a0;
extern void func_02027e44(u32 a);

void func_ov003_02138864(u32 i)
{
    O *o = data_ov003_0213f0a0->p[i];
    if (o != 0) {
        func_02027e44(o->h);
        o->a = 0;
        data_ov003_0213f0a0->p[i] = 0;
    }
    data_ov003_0213f0a0->st[i] = 0;
}
