#include "types.h"

typedef struct {
    u8 f0;
    u8 pad[3];
    u32 f4;
} E;

extern void Mem_FreeAny(u32 p);

void Efx_ReleaseOamSpriteEntryBuffer(E *e)
{
    if (e == 0 || e->f4 == 0) {
        return;
    }
    Mem_FreeAny(e->f4);
    e->f4 = 0;
    e->f0 = 0;
}
