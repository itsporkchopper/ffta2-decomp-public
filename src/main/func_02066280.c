#include "types.h"
typedef struct N { struct N *next; } N;
extern void UnitActorManager_StepFrameSequenceEntry(u8 *, N *);
void func_02066280(u8 *a)
{
    N *p = *(N **)(a + 0x70);
    goto cond;
body:
    UnitActorManager_StepFrameSequenceEntry(a, p);
    p = p->next;
cond:
    if (p != 0) goto body;
}
