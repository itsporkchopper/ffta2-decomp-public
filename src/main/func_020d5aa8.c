#include "types.h"

typedef struct { u8 a, b, c, d, e, f, g, h; } Ent;
typedef struct { u32 f0; u8 pad[4]; u8 n; u8 p9[3]; Ent e[1]; } Tab;
typedef struct { u8 a, b, c; } Key;

typedef struct {
    u8 p0[6];
    u8 b6;
    u8 p7;
    u32 f8;
    u8 pc[4];
} Slot;

typedef struct {
    u8 p0[4];
    s16 h4, h6, h8, ha;
    u8 pc[4];
    s16 h10, h12, h14, h16;
    Slot sl[2];
    u8 f38;
    u8 p39[7];
    u32 flags;
    u8 p44[3];
    u8 f47;
} G0;

typedef struct {
    u32 f0;
    u8 p4[0x40];
    u8 f44, f45, f46, f47;
} Dummy;

extern G0 *data_021315e4;
extern void func_02009594(void *, s32, s32);
extern void func_020d7014(void *);
extern s32 func_0208fb04(void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL func_020d5aa8(void *a, Tab *t, Key *k)
{
    s32 i;
    u32 z;
    Slot *s;
    Ent *e;
    s32 n;

    data_021315e4 = a;
    func_02009594(a, 0, 0x98);
    i = 0;
    z = 0;
    *(Tab **)data_021315e4 = t;
    ((u8 *)data_021315e4)[0x44] = 0;
    goto c0;
b0:
    s = &data_021315e4->sl[i];
    s->f8 = z;
    func_020d7014(s->pc);
    s->b6 = 0x1f;
    i++;
c0:
    if (i < 2) goto b0;
    data_021315e4->flags |= 0x20;
    data_021315e4->flags |= 0x40;
    data_021315e4->f38 = 0xff;
    if (func_0208fb04((u8 *)data_021315e4 + 4) == 0) {
        data_021315e4->h4 = 0x100;
        data_021315e4->h6 = 0;
        data_021315e4->h8 = 0x300;
        data_021315e4->ha = 0x200;
    }
    i = 0;
    data_021315e4->h10 = data_021315e4->h4;
    data_021315e4->h12 = data_021315e4->h6;
    data_021315e4->h14 = data_021315e4->h8;
    data_021315e4->h16 = data_021315e4->ha;
    data_021315e4->f47 = i;
    if (t == 0) {
        return i;
    }
    {
        n = t->n;
        if (n != 0) {
            e = t->e;
            goto c1;
        b1:
            if (k->c == 0xff && e->g != 0xff) goto nx;
            if (e->g != 0xff && e->g != k->c) goto nx;
            if (e->a == k->a && e->b == k->b) {
                ((u8 *)data_021315e4)[0x45] = i;
                goto done;
            }
        nx:
            i++;
            e++;
        c1:
            if (i < n) goto b1;
        }
    done:
        if (i < t->n) {
            ((u8 *)data_021315e4)[0x44] = 1;
            return 1;
        }
    }
    return 0;
}
