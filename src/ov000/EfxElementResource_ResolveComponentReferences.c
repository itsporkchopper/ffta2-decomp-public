#include "types.h"

typedef struct {
    u8 pad0[0x88];
    u8 f88, f89, f8a, f8b, f8c, f8d, f8e;
    u8 pad8f[9];
    void *f98, *f9c, *fa0, *fa4, *fa8;
} O;
extern void *Efx_FindResourceNodeByKeyParts(void *, s32, s32);

void EfxElementResource_ResolveComponentReferences(O *o) {
    switch (o->f88) {
    case 0:
        break;
    case 1:
        o->f98 = 0;
        if (o->f89 != 0) {
            o->f98 = Efx_FindResourceNodeByKeyParts(0, 0x54, o->f89);
        }
        break;
    case 2:
        o->f9c = 0;
        o->fa0 = 0;
        if (o->f8a != 0) {
            o->f9c = Efx_FindResourceNodeByKeyParts(0, 0x52, o->f8a);
        }
        if (o->f8b != 0) {
            if (o->f8b & 0x80) {
                o->fa0 = Efx_FindResourceNodeByKeyParts(0, 0x53, o->f8b & 0x7f);
            } else {
                o->fa0 = Efx_FindResourceNodeByKeyParts(0, 0x52, o->f8b);
            }
        }
        break;
    case 3:
        o->fa4 = 0;
        o->fa8 = 0;
        if (o->f8d != 0) {
            o->fa4 = Efx_FindResourceNodeByKeyParts(0, 0x50, o->f8d);
        }
        if (o->f8e != 0) {
            o->fa8 = Efx_FindResourceNodeByKeyParts(0, 0x51, o->f8e);
        }
        break;
    case 4:
        break;
    }
}
