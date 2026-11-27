#include "types.h"
extern BOOL UnitActor_IsBaseOrFlagAnimationId(u32);
typedef struct { u8 pad[0x10]; u8 *p; } Q;
typedef struct { u8 pad[0x74]; Q *f74; } O;
void UnitActor_UpdateSinglePieceDrawMode(u8 *self, u32 b)
{
    O *o = (O *)self;
    u8 *q;
    if (o->f74 == 0) return;
    if (b) {
        if (UnitActor_IsBaseOrFlagAnimationId(*(u16 *)(o->f74->p + 0x14a)) || (*(u16 *)(self + 0xda) & 0x400) || (self[0xf4] & 0x80)) {
            if (!(*(u16 *)(self + 0xda) & 0x100)) {
                *(u32 *)(o->f74->p + 0x144) |= 0x40;
                return;
            }
        }
    }
    *(u32 *)(o->f74->p + 0x144) &= ~0x40;
}
