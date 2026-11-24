#include "types.h"

typedef struct E {
    u8 kind;
    u8 pad1[0x13];
    struct E *prev;
    struct E *next;
} E;

typedef struct { u8 pad[0x44]; u8 k; } Kd;
typedef struct { u8 pad[0x6c]; s8 b0 : 1; } S6c;

typedef struct O {
    u8 pad0[0x8];
    u32 f8;
    u8 f0c;
    u8 f0d;
    u8 f0e;
    u8 f0f;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18;
    u32 f1c;
    u32 f20;
    s32 f24;
    u8 pad28[0xec - 0x28];
    u8 *fec;
    Kd *ff0;
    u8 *ff4;
    u32 ff8;
    E *ffc;
    u32 f100;
    u8 *f104;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 pad108b : 5;
    u8 f109;
    u8 pad10a;
    s8 f10b;
} O;

typedef struct { u8 pad[0xc]; s8 f0c; } Sc;

extern O *gEfxCurrentNode;
extern u32 gEfxCurrentInstance;
extern Sc *data_02128f44;
extern S6c *data_02128f3c;

extern void EfxNode_ResetState(O *, u32);
extern void *Mem_AllocTailByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 func_0202e9a8(O *, s32);

/* Allocate o->f14 list nodes of SZ bytes, zero them and link them into a
 * doubly linked list (prev at +0x14, next at +0x18), tagging each with K. */
#define POOL(SZ, K) { \
    u8 *base; \
    base = Mem_AllocTailByCategory(o->f14 * (SZ), 0); \
    if (base == 0) goto fail; \
    MI_CpuFill8(base, 0, o->f14 * (SZ)); \
    o->ffc = (E *)base; \
    o->ff8 = 0; \
    o->f100 = 0; \
    o->ff4 = (u8 *)o->ffc; \
    i = 0; \
    goto c##K; \
b##K: { \
    s32 off; \
    if (i == 0) { \
        off = i * (SZ); \
        *(E **)(base + off + 0x14) = 0; \
    } else { \
        off = i * (SZ); \
        *(E **)(base + off + 0x14) = (E *)(base + (i - 1) * (SZ)); \
    } \
    if (i == o->f14 - 1) { \
        *(E **)(base + off + 0x18) = 0; \
    } else { \
        *(E **)(base + off + 0x18) = (E *)(base + (i + 1) * (SZ)); \
    } \
    *(u8 *)(base + off) = (K); \
    } \
    i++; \
c##K: \
    if (i < o->f14) goto b##K; \
    } \
    break

/* Same, with the node offset written inline (case 0xd6). */
#define POOLP(SZ, K) { \
    u8 *base; \
    base = Mem_AllocTailByCategory(o->f14 * (SZ), 0); \
    if (base == 0) goto fail; \
    MI_CpuFill8(base, 0, o->f14 * (SZ)); \
    o->ffc = (E *)base; \
    o->ff8 = 0; \
    o->f100 = 0; \
    o->ff4 = (u8 *)o->ffc; \
    i = 0; \
    goto c##K; \
b##K: \
    if (i == 0) { \
        *(E **)(base + i * (SZ) + 0x14) = 0; \
    } else { \
        *(E **)(base + i * (SZ) + 0x14) = (E *)(base + (i - 1) * (SZ)); \
    } \
    if (i == o->f14 - 1) { \
        *(E **)(base + i * (SZ) + 0x18) = 0; \
    } else { \
        *(E **)(base + i * (SZ) + 0x18) = (E *)(base + (i + 1) * (SZ)); \
    } \
    *(u8 *)(base + i * (SZ)) = (K); \
    i++; \
c##K: \
    if (i < o->f14) goto b##K; \
    } \
    break

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
u32 func_0202dd74(O *o, u8 *a1, Kd *a2, u32 a3, u32 a4, u32 a5, u32 a6, u8 *a7)
{
    s32 i;

    gEfxCurrentNode = o;
    EfxNode_ResetState(o, o->f0d);
    o->f8 = gEfxCurrentInstance;
    o->f10 = a5;
    o->f0e = a6;
    o->f14 = *(u16 *)(a1 + 0x252);
    o->f0f = *(u16 *)(a1 + 0x220);
    o->fec = a1;
    o->f104 = a7;
    o->f0c = 1;
    o->f24 = 0;
    o->f20 = a4;
    o->f1c = a3;
    o->ff0 = a2;
    if (a7 != 0) {
        o->f10b = *(s8 *)(*(u8 **)(o->f104 + 4) + 0x10b);
    } else {
        o->f10b = data_02128f44->f0c;
        o->b2 = data_02128f3c->b0;
    }
    switch (a2->k) {
    case 0: POOL(0x1f8, 0);
    case 2: POOL(0x260, 2);
    case 5: POOL(0x274, 5);
    case 0xa2: POOL(0x270, 0xa2);
    case 13: POOL(0x218, 13);
    case 14: POOL(0x214, 14);
    case 0xd2: POOL(0x204, 0xd2);
    case 0xd4: POOL(0x384, 0xd4);
    case 0xd5: POOL(0x228, 0xd5);
    case 0xd6: POOLP(0x200, 0xd6);
    case 15: POOL(0x4a8, 15);
    case 16: POOL(0x214, 16);
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        break;
    }
    func_0202e9a8(o, 0);
    return 1;
fail:
    return 0;
}
