#include "types.h"

extern int func_020e8b6c(void);
extern int func_ov004_02134798(int);
extern int func_ov004_021347d8(int);
extern void func_ov004_02137d58(void *, int, int);

typedef struct { s8 id; u8 pad[3]; s32 val; } T;
typedef struct {
    u8 pad0[0x12];
    s8 n12;
    s8 n13;
    u8 pad14[4];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;
typedef struct {
    u8 pad0[0x114];
    E ents[6];
    u8 pad_a[0x924 - 0x114 - 6 * 0x118];
    T t[6];
    u8 pad_b[0x9f0 - 0x924 - 6 * 8];
    s32 f9f0;
} D;
typedef struct { u32 a; u32 i; D *d; } G;
extern G data_ov004_0213e0c8;


#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov004_02137fec(void)
{
    E *e;
    int n;
    T *t;
    int ka;
    T *src;
    int kb;
    T *tab;
    int j;
    int i;
    int k;
    T *nx;

    tab = data_ov004_0213e0c8.d->t;
    i = 0;
    goto c1;
b1:
    tab[i].id = -1;
    tab[i].val = 0;
    i++;
c1:
    if (i < 6) goto b1;

    i = 0;
    goto c2;
b2:
    {
        e = &data_ov004_0213e0c8.d->ents[i];
        j = 0;
        n = e->n12;
        goto c2j;
b2j:
        if (e->slot[j].used != 0) n++;
        j++;
c2j:
        if (j < 16) goto b2j;
        tab[i].id = e->n13;
        tab[i].val = n;
    }
    i++;
c2:
    if (i < func_020e8b6c()) goto b2;

    i = 0;
    goto c3;
b3:
    j = i + 1;
    goto c3j;
b3j:
    if (tab[i].val > tab[j].val) goto next;
    if (tab[i].val == tab[j].val) {
        ka = func_ov004_021347d8(func_ov004_02134798(tab[i].id));
        kb = func_ov004_021347d8(func_ov004_02134798(tab[j].id));
        if (ka == 4) ka = -1;
        if (kb == 4) kb = -1;
        if (ka < kb) func_ov004_02137d58(tab, i, j);
    } else {
        func_ov004_02137d58(tab, i, j);
    }
next:
    j++;
c3j:
    if (j < func_020e8b6c()) goto b3j;
    i++;
c3:
    if (i < func_020e8b6c()) goto b3;

    if (data_ov004_0213e0c8.d->f9f0 == 0) return;
    i = 0;
    goto c4;
b4:
    if (tab[i].id == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        src = &tab[k];
        nx = &tab[j];
        nx->id = src->id;
        j = k;
        nx->val = src->val;
        src->id = -1;
        src->val = 0;
c4j:
        if (j < func_020e8b6c() - 1) goto b4j;
    }
    i++;
c4:
    if (i < func_020e8b6c()) goto b4;
    (&tab[func_020e8b6c()])[-1].id = 0x20;
    (&tab[func_020e8b6c()])[-1].val = 0;
}
