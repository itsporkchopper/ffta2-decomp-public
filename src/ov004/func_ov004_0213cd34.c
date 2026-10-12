#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u8 b12;
    u8 pad13;
    u8 arr14[4];
    struct {
        u8 a;
        u8 pad[3];
        s32 b;
        s32 c;
        s32 d;
    } e[16];
} Ent;

extern u8 data_ov004_0213e0c8[];

void func_ov004_0213cd34(int idx)
{
    Ent *p = (Ent *)(*(u8 **)(data_ov004_0213e0c8 + 8) + 0x114 + idx * 0x118);
    int i;
    p->b12 = 0;
    i = 0;
    goto c1;
b1:
    p->arr14[i] = 0;
    i++;
c1:
    if (i < 4) goto b1;
    i = 0;
    goto c2;
b2:
    {
        p->e[i].a = 0;
        p->e[i].b = 0;
        p->e[i].c = 0;
        p->e[i].d = 0;
    }
    i++;
c2:
    if (i < 16) goto b2;
}
