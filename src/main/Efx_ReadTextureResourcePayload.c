#include "types.h"

typedef struct {
    u8 pad0[0xa0];
    u8 a0, a1, a2;
    u8 fl : 1;
    u16 a4, a6, a8, aa;
    u8 pad2[4];
    u32 b0, b4;
    u8 pad3[0xc4 - 0xb8];
    u32 c4;
} N;

typedef struct {
    u8 pad[2];
    u8 lo : 3;
    u8 bit : 1;
} G;

extern G *gEfxCurrentResourceGroup;
extern void Efx_ReleaseTextureResourcePayload(N *);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Mem_AllocByCategory(u32, u32);
extern u32 Mem_GetLargestAllocatableSize(u32);
extern s32 Efx_QueueTextureResourceUploads(N *);

#pragma opt_propagation off
#pragma opt_lifetimes off
u8 *Efx_ReadTextureResourcePayload(N *n, s8 *p0) {
    s8 *p;
    u32 sz;
    s32 t;
    Efx_ReleaseTextureResourcePayload(n);
    t = *p0;
    p = p0 + 1;
    n->a0 = t;
    if ((t & 0xff) == 0xff) goto end;
    n->a2 = p[1];
    MI_CpuCopy8(p + 3, &n->a4, 2);
    MI_CpuCopy8(p + 5, &n->a6, 2);
    MI_CpuCopy8(p + 7, &n->a8, 2);
    MI_CpuCopy8(p + 9, &n->aa, 2);
    p += 0xf;
    if (gEfxCurrentResourceGroup->bit != 0) n->fl = 1;
    else n->fl = 0;
    if (n->a2 != 0) {
        switch (n->a0) {
        case 0: case 0x80: sz = n->a2 << 6; break;
        case 1: case 0x81: sz = n->a2 << 10; break;
        case 6: case 7: case 8: sz = n->a2 << 1; break;
        default: return 0;
        }
        if (n->fl) {
            n->b4 = (u32)p;
            p += sz;
        } else {
            n->b4 = Mem_AllocByCategory(sz, 2);
            MI_CpuCopy8(p, (void *)n->b4, sz);
            p += sz;
        }
    }
    switch (n->a0) {
    case 0: sz = (s32)((u32)n->a4 * n->a6) / 2; break;
    case 1: case 6: case 7: sz = (u32)n->a4 * n->a6; break;
    case 8: sz = (s32)((u32)n->a4 * n->a6) / 4; break;
    case 0x80: sz = (u32)n->a4 * n->a6 * 4; break;
    case 0x81: sz = (u32)n->a4 * n->a6 * 4; break;
    case 2: sz = (u32)n->a4 * n->a6 * 2; break;
    case 3: sz = (u32)n->a4 * n->a6 * 3; break;
    case 4: sz = (u32)n->a4 * n->a6 * 4; break;
    case 0xff: goto end;
    default: goto end;
    }
    if (n->fl) {
        n->b0 = (u32)p;
        p += sz;
    } else {
        if (sz > Mem_GetLargestAllocatableSize(5)) n->b0 = Mem_AllocByCategory(sz, 0);
        else n->b0 = Mem_AllocByCategory(sz, 2);
        MI_CpuCopy8(p, (void *)n->b0, sz);
        p += sz;
    }
    switch (n->a0) {
    case 6: n->c4 = 6; break;
    case 7: n->c4 = 1; break;
    case 8: n->c4 = 5; break;
    default: n->c4 = 0; break;
    }
    Efx_QueueTextureResourceUploads(n);
end:
    return p;
}
