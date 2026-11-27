#include "types.h"

typedef struct {
    u32 *p;
    u8 pad[8];
    u8 c;
} Sub34;

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 *f14;
    u8 *f18;
    u8 *f1c;
    u32 *f20;
    u8 n24;
    u8 n25;
    u8 n26;
    u8 pad[0x44 - 0x27];
} Obj;

extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *EfxAux_ReadColorCurve(void *, u8 *);
extern u8 *EfxAux_ReadVectorCurve(void *, u8 *);
extern u8 *EfxAux_ReadScalarTrack(void *, u8 *);
extern u32 Efx_FindResourceNodeByKeyParts(u32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
Obj *EfxAux_ParseResource(u8 *src, u32 flag)
{
    s32 i;
    u32 *q;
    s32 k;
    s32 j;
    Obj *o;

    o = Mem_AllocByCategory(0x44, 0);
    MI_CpuFill8(o, 0, 0x44);
    o->n24 = *src++;
    if (o->n24 != 0) {
        o->f0 = Mem_AllocByCategory(o->n24 * 0x44, 0);
        MI_CpuFill8(o->f0, 0, o->n24 * 0x44);
        o->f4 = Mem_AllocByCategory(o->n24, 0);
        MI_CpuFill8(o->f4, 0, o->n24);
        i = 0;
        goto c1;
    b1:
        src = EfxAux_ReadColorCurve(o->f0 + i * 0x44, src);
        o->f4[i] = *src - 1;
        src++;
        i++;
    c1:
        if (i < o->n24) goto b1;
    }
    o->n25 = *src++;
    if (o->n25 != 0) {
        o->f8 = Mem_AllocByCategory(o->n25 * 0x34, 0);
        MI_CpuFill8(o->f8, 0, o->n25 * 0x34);
        o->fc = Mem_AllocByCategory(o->n25 * 0x34, 0);
        MI_CpuFill8(o->fc, 0, o->n25 * 0x34);
        o->f10 = Mem_AllocByCategory(o->n25 << 4, 0);
        MI_CpuFill8(o->f10, 0, o->n25 << 4);
        o->f14 = Mem_AllocByCategory(o->n25 * 0x44, 0);
        MI_CpuFill8(o->f14, 0, o->n25 * 0x44);
        o->f18 = Mem_AllocByCategory(o->n25, 0);
        MI_CpuFill8(o->f18, 0, o->n25);
        i = 0;
        goto c2;
    b2:
        src = EfxAux_ReadVectorCurve(o->f8 + i * 0x34, src);
        src = EfxAux_ReadVectorCurve(o->fc + i * 0x34, src);
        src = EfxAux_ReadScalarTrack(o->f10 + i * 16, src);
        src = EfxAux_ReadColorCurve(o->f14 + i * 0x44, src);
        o->f18[i] = *src - 1;
        src++;
        i++;
    c2:
        if (i < o->n25) goto b2;
    }
    o->n26 = *src++;
    if (o->n26 != 0) {
        o->f1c = Mem_AllocByCategory(o->n26, 0);
        MI_CpuFill8(o->f1c, 0, o->n26);
        o->f20 = Mem_AllocByCategory(o->n26 << 2, 0);
        MI_CpuFill8(o->f20, 0, o->n26 << 2);
        i = 0;
        goto c3;
    b3:
        o->f1c[i] = *src++;
        if (flag != 0) {
            if (o->f1c[i] == 1) {
                o->f20[i] = Efx_FindResourceNodeByKeyParts(0, 0x50, 5);
            } else if (o->f1c[i] == 3) {
                o->f20[i] = Efx_FindResourceNodeByKeyParts(0, 0x50, 1);
            }
        } else {
            o->f20[i] = Efx_FindResourceNodeByKeyParts(0, 0x50, 6);
        }
        i++;
    c3:
        if (i < o->n26) goto b3;
    }
    if (flag != 0) {
        i = 0;
        goto c4;
    b4:
        {
            Sub34 *s = (Sub34 *)(o->f8 + i * 0x34);
            j = 0;
            goto c5;
        b5:
            q = s->p;
            k = j * 2 + 1;
            q[k] += 0x1555;
            j++;
        c5:
            if (j < s->c) goto b5;
        }
        i++;
    c4:
        if (i < o->n25) goto b4;
    }
    return o;
}
