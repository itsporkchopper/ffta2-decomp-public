#include "types.h"

typedef struct {
    u8 pad0[0x1ec];
    u8 f1ec;
    u8 f1ed;
    u8 pad1ee[4];
    u16 nib : 4;
    u16 mid : 4;
    u16 b8 : 1;
} Obj;

typedef struct {
    u32 id;
    u32 f4;
    u32 f8;
    Obj *fc;
    u8 pad10[8];
    s8 f18;
    u8 pad19[3];
} Slot;

extern Slot gEfxMapHandleEntries[8];
extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern s32 Efx_StartInstanceSequence(Obj *, s32);

#pragma opt_strength_reduction off
s32 EfxMap_StartSequence(u32 id, s32 v)
{
    s32 i;
    Slot *s;

    if (v <= 0) return 0;
    if (v >= 11) return 0;
    i = 0;
    goto c;
b:
    s = &gEfxMapHandleEntries[i];
    if (s->id == 0) return 0;
    if (s->id == id) {
        if (s->fc == 0) return 0;
        Efx_SetTextureResourceHeapId(2);
        Mem_SetAllocMode(4);
        if (Efx_StartInstanceSequence(s->fc, v) == 0) {
            Efx_ResetTextureResourceHeapSelection();
            Mem_ResetAllocMode();
            return 0;
        }
        s->fc->nib = v;
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 1;
    }
    i++;
c:
    if (i < 8) goto b;
    return 0;
}
