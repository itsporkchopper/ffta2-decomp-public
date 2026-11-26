#include "types.h"

typedef struct O {
    u8 pad[0x90];
    u32 f0 : 1;
    u32 fpad : 31;
} O;

extern void NameEntry_UpdateActionVisuals(O *);

void NameEntry_SetActionInputBlocked(O *o, u32 x)
{
    if (o != 0) o->f0 = x;
    NameEntry_UpdateActionVisuals(o);
}
