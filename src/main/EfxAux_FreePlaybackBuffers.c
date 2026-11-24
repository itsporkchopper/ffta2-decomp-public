#include "types.h"

typedef struct {
    u8 pad0[0x28];
    u32 f28;
    void *f2c;
    void *f30;
    void *f34;
    void *f38;
    void *f3c;
} Obj;

extern void Mem_FreeAny(void *);

void EfxAux_FreePlaybackBuffers(Obj *o)
{
    o->f28 = 0;
    if (o->f2c != 0) {
        Mem_FreeAny(o->f2c);
        o->f2c = 0;
    }
    if (o->f30 != 0) {
        Mem_FreeAny(o->f30);
        o->f30 = 0;
    }
    if (o->f34 != 0) {
        Mem_FreeAny(o->f34);
        o->f34 = 0;
    }
    if (o->f38 != 0) {
        Mem_FreeAny(o->f38);
        o->f38 = 0;
    }
    if (o->f3c != 0) {
        Mem_FreeAny(o->f3c);
        o->f3c = 0;
    }
}
