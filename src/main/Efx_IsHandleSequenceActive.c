#include "types.h"

typedef struct T { u8 pad[4]; } T;
typedef struct O {
    u8 type;
    u8 pad0[3];
    u32 h;
    u8 pad1[0x38 - 8];
    u8 f38[8];
    T *f40;
    u8 pad2[0x1d0 - 0x44];
    u8 *owner;
    u8 pad3[0x22c - 0x1d4];
} O;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void *data_02128b60;
extern void *gEfxCurrentSequenceSlots;
extern void *data_02128b80;
extern O *Efx_FindInstance(O *k);
extern void Efx_CopyInstanceStateToContext(O *o);
extern u32 EfxSequence_IsTagActive(T *t, u32 b);

u32 Efx_IsHandleSequenceActive(u32 h, u32 b)
{
    O k;
    O *o;
    T *t;
    u8 *p;
    k.type = (h >> 28) & 0xf;
    k.h = h;
    o = Efx_FindInstance(&k);
    if (o == 0) return 0;
    t = o->f40;
    if (t == 0) return 0;
    p = o->owner;
    data_02128f1c = p + 0x10;
    data_02128f34 = p + 0x1c;
    data_02128b64 = p + 0x220;
    data_02128b84 = p + 0x224;
    data_02128b74 = p + 0x228;
    gEfxCurrentResourceGroup = p;
    data_02128b60 = (u8 *)o + 0x38;
    gEfxCurrentSequenceSlots = (u8 *)o + 0x40;
    data_02128b80 = (u8 *)o + 0x88;
    gEfxCurrentInstance = o;
    Efx_CopyInstanceStateToContext(o);
    return EfxSequence_IsTagActive(t, b & 0xff);
}
