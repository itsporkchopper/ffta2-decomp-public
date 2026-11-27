#include "types.h"
typedef struct { u8 pad[0x144]; u32 w; } Q;
typedef struct { u8 pad[0x10]; Q *q; } R;
typedef struct { u8 pad[0x74]; R *r; u8 pad2[0x7c]; u8 b; } O;
void UnitActor_SetTextureUploadOnReuseSuppressed(u8 *o, s32 v)
{
    O *p = (O *)o;
    p->b &= ~2;
    if (v != 0) p->b |= 2;
    if (p->r == 0) return;
    p->r->q->w &= ~0x40000000;
    if (v == 0) return;
    p->r->q->w |= 0x40000000;
}
