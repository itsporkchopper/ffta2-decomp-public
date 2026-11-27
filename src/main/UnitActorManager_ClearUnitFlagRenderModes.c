#include "types.h"
typedef struct N { struct N *next; u8 pad[0xd6]; u16 f; } N;
void UnitActorManager_ClearUnitFlagRenderModes(u8 *p)
{
    N *n = *(N **)(p + 0x25a0);
    goto cond;
body:
    n->f &= ~0x1800;
    n = n->next;
cond:
    if (n != 0) goto body;
}
