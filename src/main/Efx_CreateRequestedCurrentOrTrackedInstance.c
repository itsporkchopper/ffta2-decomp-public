#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 data[1];
} M;

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} E;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w4;
    u32 w8;
    u32 h;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    u32 w24;
    u32 w28;
    u32 w2c;
} Req;

extern E gEfxTrackedSequenceEntries[4];
extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} gEfxPoolSharedMagicResourceHandle[];
extern struct {
    u8 pad[0x80];
    u32 w80;
} gEfxPoolResourceHeapOverrideIds;
extern void Map_PauseAllTextureAnimations(void);
extern u32 EfxCommon_CreateInstance(u32, void *, u32, u32);
extern void EfxCommon_SetSequenceArguments(u32, u8, u8);
extern u32 Efx_GetHandleStatus(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxPool_CreateInstance(Req *);

u32 Efx_CreateRequestedCurrentOrTrackedInstance(M *m)
{
    u8 buf[12];
    Req q2;
    Req q1;
    s32 i;
    E *e;

    Map_PauseAllTextureAnimations();
    if (m->b3 != 0) {
        i = 0;
        goto c0;
b0:
        {
            e = &gEfxTrackedSequenceEntries[i];
            if (e->b4 == 1) {
                e->b4 = 2;
                e->b6 = m->b4;
                if (m->b0 == 1) {
                    i = 0;
                    goto c1;
b1:
                    buf[i] = m->data[i];
                    i++;
c1:
                    if (i < m->b5) goto b1;
                    e->w0 = EfxCommon_CreateInstance(m->b1, buf, m->b5, e->b5);
                } else if (m->b0 == 2) {
                    e->w0 = EfxCommon_CreateInstance(m->b1, 0, 0, e->b5);
                    EfxCommon_SetSequenceArguments(e->w0, m->b5, m->data[0]);
                }
                return 1;
            }
            i++;
        }
c0:
        if (i < 4) goto b0;
        return 0;
    }
    if (gEfxPoolSharedMagicResourceHandle[0].w14 == 0) {
        return 0;
    }
    if (gEfxPoolResourceHeapOverrideIds.w80 != 0) {
        if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle[0].w14) != 2) {
            return 0;
        }
    }
    gEfxPoolSharedMagicResourceHandle[0].b18 = m->b2;
    if (m->b0 == 1) {
        i = 0;
        goto c2;
b2:
        buf[i] = m->data[i];
        i++;
c2:
        if (i < m->b5) goto b2;
        switch (gEfxPoolResourceHeapOverrideIds.w80) {
        case 0:
            gEfxPoolSharedMagicResourceHandle[0].w14 = EfxCommon_CreateInstance(m->b1, buf, m->b5, gEfxPoolSharedMagicResourceHandle[0].w14);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&q2, 0, 0x30);
            q2.b0 = m->b1;
            q2.w4 = (u32)buf;
            q2.w8 = m->b5;
            q2.h = gEfxPoolSharedMagicResourceHandle[0].w14;
            EfxPool_CreateInstance(&q2);
            return 1;
        }
    } else if (m->b0 == 2) {
        switch (gEfxPoolResourceHeapOverrideIds.w80) {
        case 0:
            gEfxPoolSharedMagicResourceHandle[0].w14 = EfxCommon_CreateInstance(m->b1, 0, 0, gEfxPoolSharedMagicResourceHandle[0].w14);
            EfxCommon_SetSequenceArguments(gEfxPoolSharedMagicResourceHandle[0].w14, m->b5, m->data[0]);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&q1, 0, 0x30);
            q1.b0 = m->b1;
            q1.b20 = m->b5;
            q1.b21 = m->data[0];
            q1.h = gEfxPoolSharedMagicResourceHandle[0].w14;
            EfxPool_CreateInstance(&q1);
            return 1;
        }
    }
    return 0;
}
