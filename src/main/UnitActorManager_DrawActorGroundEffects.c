#include "types.h"
typedef struct N { struct N *next; } N;
extern void func_02065780(u8 *, N *);
void UnitActorManager_DrawActorGroundEffects(u8 *a)
{
    N *p = *(N **)(a + 0x25a0);
    goto cond;
body:
    func_02065780(a, p);
    p = p->next;
cond:
    if (p != 0) goto body;
}
