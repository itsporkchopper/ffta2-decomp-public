#include "types.h"
extern void UnitActor_SetColor(void *a, s32 b);
typedef struct N { struct N *next; } N;
void UnitActor_ResetLinkedListColors(u8 *g)
{
    N *p = *(N **)(g + 0x25a0);
    goto cond;
body:
    UnitActor_SetColor(p, 0x7fff);
    p = p->next;
cond:
    if (p != 0) goto body;
}
