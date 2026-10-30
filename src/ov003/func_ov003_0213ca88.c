#pragma opt_rotateloops off
#pragma opt_lifetimes off
#include "types.h"
typedef enum { K_MIN=(-2147483647-1), K_MAX=2147483647 } K;
typedef struct N { s16 id; u8 b2; u8 flag; struct N *kid[8]; struct N *parent; } N;
typedef struct { s16 a; s16 b; s32 pad; } E;
typedef struct { N nodes[0x200]; N *root; s32 cnt; E *edges; s32 ecount; } Pl;
extern u8 *data_ov003_0213f0a0;
extern u32 func_ov003_0213c4d0(s32 x);
extern u32 func_ov003_0213c4e0(s32 x);
extern u32 func_ov003_0213c4f8(s32 a, s32 b, s32 c, s32 d);
extern s32 func_ov003_0213c5d4(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra);
extern void func_ov003_0213c898(N *n, s32 arg);

#define NEWNODE(NODE, OTHER, L1, L2, L3, L4) \
    { \
        NODE = &pool->nodes[pool->cnt]; \
        k = 0; \
        goto L1; \
    L2: \
        NODE->kid[k] = 0; \
        k++; \
    L1: \
        if (k < 8) goto L2; \
        NODE->parent = 0; \
        NODE->flag = 0; \
        pool->cnt = (s32)((u32)pool->cnt + 1u); \
        NODE->b2 = OTHER; \
        NODE->id = i; \
        k = 0; \
        goto L3; \
    L4: \
        if (pool->nodes[0].kid[k] == 0) { pool->nodes[0].kid[k] = NODE; goto next; } \
        k++; \
    L3: \
        if (k < 8) goto L4; \
    }

void func_ov003_0213ca88(s32 a0, s32 a1, s32 mode, s32 off) {
    signed long i;
    E *e;
    K k;
    s32 n;
    N *p;
    Pl *pool;
    pool = (Pl *)(data_ov003_0213f0a0 + 0x2de0);
    e = pool->edges;
    n = pool->ecount;
    pool->root = &pool->nodes[0];
    pool->nodes[0].parent = 0;
    pool->nodes[0].flag = 0;
    pool->nodes[0].b2 = 0xff;
    pool->nodes[0].id = -1;
    k = 0;
    goto rc;
rb:
    pool->nodes[0].kid[k] = 0;
    k++;
rc:
    if (k < 8) goto rb;
    pool->cnt = 1;
    i = 0;
    goto mc;
mb:
    k = 0;
    if (mode == 0) {
        if (func_ov003_0213c4d0(e[i].a) != 0) {
            if (func_ov003_0213c4d0(e[i].b) != 0) k = 1;
        }
    } else {
        if (func_ov003_0213c4e0((s32)((u32)off + (u32)e[i].a)) != 0) {
            if (func_ov003_0213c4e0((s32)((u32)off + (u32)e[i].b)) != 0) k = 1;
        }
    }
    if (k == 0) goto next;
    if (func_ov003_0213c4f8(e[i].a, e[i].b, mode, -1) == 0) goto next;
    if (a0 == e[i].a) {
        {          p = &pool->nodes[pool->cnt];          k = 0;          goto node_a_cond;      a2:          p->kid[k] = 0;          k++;      node_a_cond:          if (k < 8) goto a2;          p->parent = 0;          p->flag = 0;          pool->cnt = (s32)((u32)pool->cnt + 1u);          p->b2 = e[i].b;          p->id = i;          k = 0;          goto a3;      a4:          if (pool->nodes[0].kid[k] == 0) { pool->nodes[0].kid[k] = p; goto next; }          k++;      a3:          if (!(k < 8)) goto next; goto a4;      }
    } else if (a0 == e[i].b) {
        {          p = &pool->nodes[pool->cnt];          k = 0;          goto b1;      b2:          p->kid[k] = 0;          k++;      b1:          if (k < 8) goto b2;          p->parent = 0;          p->flag = 0;          pool->cnt = (s32)((u32)pool->cnt + 1u);          p->b2 = e[i].a;          p->id = i;          k = 0;          goto b3;      b4:          if (pool->nodes[0].kid[k] == 0) { pool->nodes[0].kid[k] = p; goto next; }          k++;      b3:          if (k < 8) goto b4;      }
    }
next:
    i++;
mc:
    if (i < n) goto mb;
    k = 0;
    goto empty_cond;
empty_body:
    k++;
empty_cond:
    if (k < 8) goto empty_body;
    k = 0;
    goto f1;
f0:
    if (pool->nodes[0].kid[k] != 0) {
        func_ov003_0213c5d4(pool->nodes[0].kid[k]->b2, a1, pool->nodes[0].kid[k], mode, off, a1);
    }
    k++;
f1:
    if (k < 8) goto f0;
    k = 0;
    goto g1;
g0:
    if (pool->nodes[0].kid[k] != 0) {
        *(volatile s32 *)(data_ov003_0213f0a0 + 0x7df4) = 1;
        data_ov003_0213f0a0[0x7e18] = pool->nodes[0].kid[k]->id;
        func_ov003_0213c898(pool->nodes[0].kid[k], a1);
    }
    k++;
g1:
    if (k < 8) goto g0;
}
