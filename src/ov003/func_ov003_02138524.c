#include "types.h"

typedef struct { s16 x, y; } P;
extern u8 *data_ov003_0213f0a0;
extern const s8 data_ov003_0213ee2c[];
extern s32 func_020918b4(void);
extern s32 func_020cad30(s32 a);
extern void func_0204d684(u16 a, void *b);
extern u16 func_0204c7f0(void *a);

void func_ov003_02138524(void)
{
    u8 buf[0x160];
    u8 *g;
    u8 *d;
    P *tab;
    P *e;
    s32 k;
    s32 id;
    if (*(s16 *)(data_ov003_0213f0a0 + 0x837c) != -1) return;
    if (func_020918b4() != 0) return;
    if (func_020cad30(*(s16 *)(data_ov003_0213f0a0 + 0x100)) == 0) return;
    g = data_ov003_0213f0a0;
    id = *(s16 *)(g + 0x100);
    d = *(u8 **)(g + 0xd8);
    k = data_ov003_0213ee2c[id];
    tab = (P *)(d + 8);
    e = &tab[k];
    func_0204d684((s16)(id + 0xfa0), buf);
    *(s16 *)(buf + 0) = 0;
    *(s16 *)(buf + 2) = 0;
    *(s32 *)(buf + 0x154) = 1;
    *(u16 *)(data_ov003_0213f0a0 + 0x837c) = func_0204c7f0(buf);
    *(s32 *)(data_ov003_0213f0a0 + 0x8380) = tab[k].x;
    *(s32 *)(data_ov003_0213f0a0 + 0x8384) = e->y;
}
