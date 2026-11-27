#include "types.h"

typedef struct { u8 pad[4]; s16 a; u16 b; u32 c; } A;
extern void EfxCommand_ActivateScheduledNode(void *, void *);
extern u32 EfxCommand_ExecuteTimedEvents(void *, s32, u32, u32);

u32 EfxCommand_ExecuteScheduledEntry(u8 *p, A *a)
{
    switch (p[1]) {
    case 0:
    case 1:
        EfxCommand_ActivateScheduledNode(p, a);
        return 1;
    case 2:
        return EfxCommand_ExecuteTimedEvents(p, a->a, a->b, a->c);
    default:
        return 1;
    }
}
