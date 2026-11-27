#include "types.h"
typedef struct N { struct N *next; u8 p[0xd4]; u16 fd8; } N;
typedef struct { u8 p[0x2000]; u8 q[0x5a0]; N *f5a0; } A;
void UnitActorManager_ClearNonDesaturationPaletteModes(A *a)
{
    N *n = a->f5a0;
    goto cond;
body:
    if (n->fd8 != 1) n->fd8 = 0;
    n = n->next;
cond:
    if (n != 0) goto body;
}
