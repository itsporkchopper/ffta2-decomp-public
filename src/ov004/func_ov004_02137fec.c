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
typedef struct { u32 a; u32 b; D *d; } G;
extern G data_ov004_0213e0c8;


#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov004_02137fec(void)
{
    int n, j, i, k;
    T *cur, *nx;
    T *t;

    t = data_ov004_0213e0c8.d->t;
    i = 0;
    goto c1;
b1:
    t[i].id = -1;
    t[i].val = 0;
    i++;
c1:
    if (i < 6) goto b1;

    i = 0;
    goto c2;
b2:
    {
        E *e = &data_ov004_0213e0c8.d->ents[i];
        n = e->n12;
        j = 0;
        goto c2j;
b2j:
        if (e->slot[j].used != 0) n++;
        j++;
c2j:
        if (j < 16) goto b2j;
        t[i].id = e->n13;
        t[i].val = n;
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
    if (t[i].val > t[j].val) goto next;
    if (t[i].val == t[j].val) {
        int a = func_ov004_021347d8(func_ov004_02134798(t[i].id));
        int b = func_ov004_021347d8(func_ov004_02134798(t[j].id));
        if (a == 4) a = -1;
        if (b == 4) b = -1;
        if (a < b) func_ov004_02137d58(t, i, j);
    } else {
        func_ov004_02137d58(t, i, j);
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
    if (t[i].id == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        nx = &t[k];
        cur = &t[j];
        cur->id = nx->id;
        cur->val = nx->val;
        j = k;
        nx->id = -1;
        nx->val = 0;
c4j:
        if (j < func_020e8b6c() - 1) goto b4j;
    }
    i++;
c4:
    if (i < func_020e8b6c()) goto b4;
    (&t[func_020e8b6c()])[-1].id = 0x20;
    (&t[func_020e8b6c()])[-1].val = 0;
}
