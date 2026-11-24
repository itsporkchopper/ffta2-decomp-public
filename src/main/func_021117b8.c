#include "types.h"

typedef struct { u16 a, b; } Pt;
extern u32 data_021326d4;
extern Pt data_021326d8[4];
extern void ItemInfo_RequestRefresh();

void func_021117b8(Pt *p)
{
    u32 n;
    Pt *d;
    ItemInfo_RequestRefresh();
    data_021326d4 = 3;
    d = data_021326d8;
    n = 4;
    do {
        u32 x = p->a;
        u32 y = p->b;
        p++;
        n--;
        d->a = x;
        d->b = y;
        d++;
    } while (n != 0);
}
