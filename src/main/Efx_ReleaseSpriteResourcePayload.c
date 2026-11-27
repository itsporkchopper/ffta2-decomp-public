#include "types.h"
typedef struct {
    u8 p0[0x10]; u32 f10, f14, f18; u16 f1c; u8 f1e, f1f; u32 f20; s16 fl : 1;
} O;
extern void Mem_FreeAny();
void Efx_ReleaseSpriteResourcePayload(O *o) {
    if (o->fl == 0) {
        if (o->f10) Mem_FreeAny();
        if (o->f14) Mem_FreeAny();
        if (o->f18) Mem_FreeAny();
    }
    o->f10 = 0; o->f14 = 0; o->f18 = 0;
    o->f1c = 0; o->f20 = 0; o->f1e = 0; o->f1f = 0;
    o->fl = 0;
}
