#include "types.h"
typedef struct N { struct N *next; u8 pad[0xd6]; u16 f; } N;
extern s32 UnitActorManager_StepActorMovement(void *a, N *n);
void UnitActorManager_StepPendingMovements(u8 *a)
{
    N *n = *(N **)(a + 0x25a0);
    goto cond;
body:
    if (n->f & 2) {
        if (UnitActorManager_StepActorMovement(a, n) != 0) n->f &= ~2;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
