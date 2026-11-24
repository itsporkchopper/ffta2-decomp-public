#include "types.h"

extern void EfxNode_ReleaseAll(u8 *p);

u8 *EfxNode_ProcessClearCommand(u8 *payload)
{
    EfxNode_ReleaseAll(payload);
    return payload + 2;
}
