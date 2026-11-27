#include "types.h"
typedef struct E {
    u32 f0a : 5;
    u32 f5 : 4;
    u32 f9 : 17;
    u32 f26 : 1;
    u32 rest : 5;
    u32 pad[7];
    u32 w20;
    u32 pad2[2];
    u16 h2c;
    u16 pad3;
    u16 h30;
    u16 pad4;
    u16 h34;
    u16 pad5;
    u16 h38;
} E;
extern E *Graphics_GetDisplayResourceNode(u32 a, u32 i);
extern u8 *Graphics_GetDisplayResourceEntry(u32 a, u32 i);
s32 Graphics_CalculateDisplayTreeStorageSize(u32 a, u32 b, u32 c, u32 d)
{
E *e;
E *p;
E *q;
s32 sum;
u32 m;
    sum = 0;
    e = Graphics_GetDisplayResourceNode(a, c);
    goto ec;
eb:
    {
        m = 0;
        if (!e->f26) {
            p = e;
            goto pc;
        pb:
            q = p;
            goto qc;
        qb:
            if (q->f5 != 0) {
                u8 *x = Graphics_GetDisplayResourceEntry(b, q->w20);
                if (x != 0) {
                    if (m < *x) m = *x;
                }
            }
            q = Graphics_GetDisplayResourceNode(a, q->h38);
        qc:
            if (q != 0) goto qb;
            p = Graphics_GetDisplayResourceNode(a, p->h34);
        pc:
            if (p != 0) goto pb;
        }
        if (d == 0) sum += 0x3c;
        sum += m * 2;
        if (e->h2c != 0xffff) sum += Graphics_CalculateDisplayTreeStorageSize(a, b, e->h2c, d);
        e = Graphics_GetDisplayResourceNode(a, e->h30);
    }
ec:
    if (e != 0) goto eb;
    return sum;
}
