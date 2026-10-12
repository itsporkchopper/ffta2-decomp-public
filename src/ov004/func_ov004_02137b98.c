#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern const s8 data_ov004_0213dd80[];

typedef struct {
    u8 *ptr[4];
    u8 pad10;
    s8 sel;
    s8 cap;
    u8 pad13;
    s8 flag[4];
} E;

void func_ov004_02137b98(int idx, int k)
{
    E *e = (E *)(data_ov004_0213e0c8.p + 0x114 + idx * 0x118);
    int m;
    u8 *q;

    if ((u8)(s8)(k - 4) <= 1) {
        e->sel = 4;
        return;
    }
    if (((u32 *)e)[k] == 0) return;
    if (e->flag[k] != 0) return;
    e->sel = k;
    m = data_ov004_0213dd80[e->sel];
    if (m == 0) return;
    q = ((u8 **)e)[e->sel];
    if (*q == 0) return;
    *q = *q - 1;
    e->sel = 4;
    e->cap = e->cap + m;
}
