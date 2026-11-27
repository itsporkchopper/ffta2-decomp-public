#include "types.h"

typedef struct {
    u8 pad0[0xa0];
    u8 a0, a1, a2, a3;
    u16 a4, a6, a8, aa;
    u8 pad2[4];
    u32 b0, b4, b8, bc;
    u8 c0, c1;
} N;

extern u32 gEfxTextureResourceHeapId;
extern s32 FX_ModS32(s32, s32);
extern s32 Heap_AllocById(s32, s32);
extern void GraphicsTransfer_QueuePaletteBuffer(u32, s32, s32, s32);
extern void GraphicsTransfer_QueueBuffer(u32, u32, s32, s32);
extern u8 Efx_GetTextureDimensionExponent(u16);

#pragma opt_strength_reduction off
s32 Efx_QueueTextureResourceUploads(N *n) {
    u32 s;
    u32 sz;
    s32 r;
    s32 i;
    if (n->b0 == 0) return 0;
    s = n->a2 << 1;
    if (FX_ModS32(s, 4) != 0) {
        s += 4 - FX_ModS32(s, 4);
    }
    n->bc = Heap_AllocById(3, s);
    r = n->bc;
    if (r == -1) return 0;
    GraphicsTransfer_QueuePaletteBuffer(n->b4, r, s, 1);
    n->b4 = 0;
    if (n->a0 != 8) {
        sz = n->a4 * n->a6;
        n->b8 = Heap_AllocById(gEfxTextureResourceHeapId, sz);
        r = n->b8;
        if (r == -1) return 0;
        if (sz >= 0x4000) {
            i = 1;
            goto cond;
        body:
            GraphicsTransfer_QueueBuffer(n->b0 + (i << 12), n->b8 + (i << 12), 0x1000, 0);
            i++;
        cond:
            if (i < (s32)(sz >> 12)) goto body;
            GraphicsTransfer_QueueBuffer(n->b0, n->b8, 0x1000, 1);
        } else {
            GraphicsTransfer_QueueBuffer(n->b0, r, sz, 1);
        }
        n->b0 = 0;
    }
    n->c0 = Efx_GetTextureDimensionExponent(n->a4);
    n->c1 = Efx_GetTextureDimensionExponent(n->a6);
    return 1;
}
