#include "types.h"

extern void EfxCommand_GetEntryBody(void *);

u8 *func_02039200(u8 *p)
{
    EfxCommand_GetEntryBody(p);
    return p + 0x20;
}
