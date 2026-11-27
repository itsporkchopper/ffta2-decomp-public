#include "types.h"

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 *f14;
    u8 *f18;
    u8 *f1c;
    u8 *f20;
    u8 n24;
    u8 n25;
} Obj;

extern void Mem_FreeAny(void *);
extern void EfxAux_ReleaseColorCurve(void *);
extern void EfxAux_ReleaseVectorCurve(void *);
extern void EfxAux_ReleaseScalarTrack(void *);
extern void EfxAux_FreePlaybackBuffers(void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void EfxAux_ClearResource(Obj *o)
{
    s32 i;

    i = 0;
    goto c1;
b1:
    EfxAux_ReleaseColorCurve(o->f0 + i * 0x44);
    i++;
c1:
    if (i < o->n24) goto b1;
    if (o->f0 != 0) {
        Mem_FreeAny(o->f0);
        o->f0 = 0;
    }
    if (o->f4 != 0) {
        Mem_FreeAny(o->f4);
        o->f4 = 0;
    }
    i = 0;
    goto c2;
b2:
    EfxAux_ReleaseVectorCurve(o->f8 + i * 0x34);
    EfxAux_ReleaseVectorCurve(o->fc + i * 0x34);
    EfxAux_ReleaseScalarTrack(o->f10 + i * 16);
    EfxAux_ReleaseColorCurve(o->f14 + i * 0x44);
    i++;
c2:
    if (i < o->n25) goto b2;
    if (o->f8 != 0) {
        Mem_FreeAny(o->f8);
        o->f8 = 0;
    }
    if (o->fc != 0) {
        Mem_FreeAny(o->fc);
        o->fc = 0;
    }
    if (o->f10 != 0) {
        Mem_FreeAny(o->f10);
        o->f10 = 0;
    }
    if (o->f14 != 0) {
        Mem_FreeAny(o->f14);
        o->f14 = 0;
    }
    if (o->f18 != 0) {
        Mem_FreeAny(o->f18);
        o->f18 = 0;
    }
    if (o->f1c != 0) {
        Mem_FreeAny(o->f1c);
        o->f1c = 0;
    }
    if (o->f20 != 0) {
        Mem_FreeAny(o->f20);
        o->f20 = 0;
    }
    EfxAux_FreePlaybackBuffers(o);
}
