#include "types.h"
typedef struct N { s16 id; u8 b2; u8 flag; struct N *kid[8]; struct N *parent; } N;
typedef struct { s16 a; s16 b; } E;
typedef struct { N pool[1]; } Pl;
extern u8 *data_ov003_0213f0a0;
extern u32 func_ov003_0213c4d0(s32 x);
extern u32 func_ov003_0213c4e0(s32 x);
extern u32 func_ov003_0213c4f8(s32 a, s32 b, s32 c, s32 d);
extern s32 func_ov003_0213c5d4(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra);

#define NEWNODE(NODE, IDX, OTHER) \
    { \
        s32 k; \
        NODE = &pool[*(s32 *)((u8 *)pool + 0x5004)]; \
        for (k = 0; k < 8; k++) NODE->kid[k] = 0; \
        NODE->flag = 0; \
        (*(s32 *)((u8 *)pool + 0x5004))++; \
        NODE->parent = par; \
        for (k = 0; k < 8; k++) { \
            if (par->kid[k] == 0) { par->kid[k] = NODE; break; } \
        } \
        NODE->b2 = 0xff; \
        NODE->id = IDX; \
        if (end == OTHER) { \
            NODE->flag = 1; \
            return 1; \
        } \
        func_ov003_0213c5d4(OTHER, end, NODE, mode, off, extra); \
    }

s32 func_ov003_0213c5d4(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra) {
    N *pool = (N *)(data_ov003_0213f0a0 + 0x2de0);
    E *e = *(E **)((u8 *)pool + 0x5008);
    s32 n = *(s32 *)((u8 *)pool + 0x500c);
    s32 i;
    for (i = 0; i < n; i++) {
        N *p;
        s32 ok;
        N *node;
        for (p = par; p != 0; p = p->parent) {
            if (p->id == i) break;
        }
        if (p != 0) continue;
        ok = 0;
        if (mode == 0) {
            if (func_ov003_0213c4d0(e[i].a) != 0) {
                if (func_ov003_0213c4d0(e[i].b) != 0) ok = 1;
            }
        } else {
            if (func_ov003_0213c4e0(off + e[i].a) != 0) {
                if (func_ov003_0213c4e0(off + e[i].b) != 0) ok = 1;
            }
        }
        if (ok == 0) continue;
        if (t == e[i].a && func_ov003_0213c4f8(t, e[i].b, mode, extra) != 0) {
            NEWNODE(node, i, e[i].b)
        } else if (t == e[i].b && func_ov003_0213c4f8(t, e[i].a, mode, extra) != 0) {
            NEWNODE(node, i, e[i].a)
        }
    }
    return 0;
}
