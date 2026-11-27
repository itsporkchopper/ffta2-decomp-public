#include "types.h"
typedef struct N { struct N *next; u8 pad[0xd6]; u16 f_da; u8 pad2[0x13]; u8 f_ef; } N;
void UnitActorManager_SetAlphaFactor(u8 *a, u32 b)
{
    N *p = *(N **)(a + 0x25a0);
    goto cond;
body:
    if (!(p->f_da & 0x40)) p->f_ef = (u8)b;
    p = p->next;
cond:
    if (p != 0) goto body;
}
