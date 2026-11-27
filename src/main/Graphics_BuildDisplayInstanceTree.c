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
typedef struct C {
    E *e;
    u32 w4;
    u32 pad8;
    u32 wc;
    u32 w10;
    u32 pad14[3];
    u8 b20;
    u8 b21;
    u8 pad22[10];
    struct C *n2c;
    struct C *n30;
    struct C *n34;
    struct C *n38;
} C;
extern E *Graphics_GetDisplayResourceNode(u32 a, u32 i);
extern u8 *Graphics_GetDisplayResourceEntry(u32 a, u32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
u8 *Graphics_BuildDisplayInstanceTree(u8 *o, u32 a, u32 b, u16 c, u32 dd, u32 *outd)
{
    u32 d = dd;
    E *e;
    E *p;
    E *q;
    C *prev;
    u32 m;
    C *cell;
    prev = 0;
    e = Graphics_GetDisplayResourceNode(a, c);
    goto ec;
eb:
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
    m <<= 1;
    cell = (C *)o;
    MI_CpuFill8(o, 0, 0x3c);
    cell->w4 = c;
    if (m == 0) {
        o += 0x3c;
    } else {
        u8 *n = o + 0x3c;
        cell->wc = (u32)n;
        cell->w10 = d;
        o = n + m;
        d += m;
    }
    cell->e = e;
    cell->b21 = 1;
    cell->b20 = 0x1f;
    if (e->h2c != 0xffff) {
        u8 *o2 = o;
        o = Graphics_BuildDisplayInstanceTree(o, a, b, e->h2c, d, &d);
        ((C *)o2)->n38 = cell;
        cell->n34 = (C *)o2;
    }
    if (prev != 0) prev->n2c = cell;
    cell->n30 = prev;
    c = e->h30;
    prev = cell;
    e = Graphics_GetDisplayResourceNode(a, c);
ec:
    if (e != 0) goto eb;
    *outd = d;
    return o;
}
