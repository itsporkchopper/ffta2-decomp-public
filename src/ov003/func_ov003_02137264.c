#include "types.h"

typedef struct { s16 x, y; } P;
typedef struct { u8 pad[4]; s32 f4, f8; } D;
typedef struct G {
    u8 pad0[0xd8]; u8 *fd8;
    u8 pad1[0x1bc - 0xdc]; D *f1bc;
} G;
extern G *data_ov003_0213f0a0;
extern s8 data_ov003_0213ee2c[];

void func_ov003_02137264(s32 a)
{
    s32 i = data_ov003_0213ee2c[a];
    u8 *b = data_ov003_0213f0a0->fd8 + 8;
    D *d = data_ov003_0213f0a0->f1bc;
    P *p = (P *)b + i;
    d->f4 = *(s16 *)(b + (i << 2)) << 12;
    data_ov003_0213f0a0->f1bc->f8 = p->y << 12;
}
