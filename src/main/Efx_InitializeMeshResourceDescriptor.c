#include "types.h"
typedef struct { s16 a; s8 b; s8 c; } In;
typedef struct {
    u32 f0, f4, f8; s16 fc; s8 fe; s8 ff; u8 p0[0x20-0x10];
    u32 f20, f24, f28, f2c; u8 p1[0x170-0x30];
    u32 f170, f174, f178, f17c, f180, f184, f188; u32 f18c;
} Out;
extern void Efx_ClearMeshResourcePayload();
void Efx_InitializeMeshResourceDescriptor(Out *o, In *i) {
    o->f0 = 0; o->f4 = 0; o->f8 = 0;
    o->fc = i->a; o->fe = i->b; o->ff = i->c;
    o->f20 = 0; o->f24 = 0; o->f28 = 0; o->f2c = 0;
    o->f170 = 0; o->f174 = 0; o->f178 = 0; o->f17c = 0;
    o->f180 = 0; o->f184 = 0; o->f188 = 0;
    o->f18c &= ~8;
    Efx_ClearMeshResourcePayload(o);
}
