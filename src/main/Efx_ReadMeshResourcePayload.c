#pragma opt_lifetimes off
#include "types.h"
typedef struct { u8 a : 1; u8 b : 1; u8 c : 1; } In;
typedef struct {
    u8 p00[0xc]; s16 fc; u8 pe[2];
    u16 h10, h12, h14, h16, h18, h1a, h1c, h1e;
    u32 f20, f24, f28, f2c; u8 p1[0x170-0x30];
    u32 f170, f174, f178, f17c, f180, f184, f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} Out;
extern void Efx_ClearMeshResourcePayload(Out *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void *Mem_AllocByCategory(u32, u32);
extern s32 Efx_FindResourceNodeByKeyParts(s32, s32, s32);
u8 *Efx_ReadMeshResourcePayload(Out *o, u8 *in) {
    u8 *p;
    u32 n;
    s32 i;
    s32 f;

    Efx_ClearMeshResourcePayload(o);
    p = in;
    f = p[0];
    o->a = f & 1;
    o->b = f >> 1;
    o->c = f >> 2;
    MI_CpuCopy8(p + 2, &o->h10, 2);
    MI_CpuCopy8(p + 4, &o->h12, 2);
    MI_CpuCopy8(p + 6, &o->h14, 2);
    MI_CpuCopy8(p + 8, &o->h16, 2);
    MI_CpuCopy8(p + 10, &o->h18, 2);
    MI_CpuCopy8(p + 12, &o->h1a, 2);
    MI_CpuCopy8(p + 14, &o->h1c, 2);
    MI_CpuCopy8(p + 16, &o->h1e, 2);
    p += 18;
    if (o->h14 != 0) {
        n = o->h14 << 4;
        if (o->d) {
            o->f20 = (u32)p;
        } else {
            o->f20 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f20, n);
        }
        p += n;
        n = 0;
        goto c14;
        b14: n++;
        c14: if ((s32)n < ((volatile Out *)o)->h14) goto b14;
    }
    if (o->h16 != 0) {
        n = o->h16 << 4;
        if (o->d) {
            o->f24 = (u32)p;
            p += n;
        } else {
            o->f24 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f24, n);
            p += n;
        }
    }
    if (o->h18 != 0) {
        n = o->h18 << 2;
        if (o->d) {
            o->f28 = (u32)p;
            p += n;
        } else {
            o->f28 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f28, n);
            p += n;
        }
    }
    if (o->h1a != 0) {
        n = o->h1a << 3;
        if (o->d) {
            o->f2c = (u32)p;
            p += n;
        } else {
            o->f2c = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f2c, n);
            p += n;
        }
    }
    if (o->h1e != 0) {
        n = o->h1e * 0x14;
        MI_CpuCopy8(p, &o->p1[0], n);
        p += n;
    }
    if (o->a) {
        n = o->h10 * 3;
        n = (n + (o->h12 << 2)) << 1;
        if (o->d) {
            o->f170 = (u32)p;
            p += n;
            o->f174 = (u32)p;
            p += n;
        } else {
            o->f170 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f170, n);
            p += n;
            o->f174 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f174, n);
            p += n;
        }
    }
    n = o->h10 + o->h12;
    if (o->d) {
        o->f188 = (u32)p;
    } else {
        o->f188 = (u32)Mem_AllocByCategory(n, 0);
        MI_CpuCopy8(p, (void *)o->f188, n);
    }
    p += n;
    n = o->h1c;
    if (n != 0) {
        if (o->d) {
            o->f180 = (u32)p;
        } else {
            o->f180 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(p, (void *)o->f180, n);
        }
        p += n;
        o->f184 = (u32)Mem_AllocByCategory(o->h1c << 2, 0);
        n = 0;
        goto c1c;
        b1c: {
            ((u32 *)o->f184)[n] = Efx_FindResourceNodeByKeyParts(o->fc, 0x52, ((u8 *)o->f180)[n]);
            n++;
        }
        c1c: if ((s32)n < o->h1c) goto b1c;
    }
    return p;
}
