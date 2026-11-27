#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u16 h; } N;
typedef struct { N *head; } H;
extern H *Battle_GetCurrentAiAbilityList(u32 o);
u32 Battle_GetListedAiAbility(u32 o, s32 idx)
{
    s32 i;
    N *n;
    n = Battle_GetCurrentAiAbilityList(o)->head;
    i = 0;
    goto c;
b:
    if (i == idx) return n->h;
    n = n->next;
    i++;
c:
    if (n != 0) goto b;
    return 0;
}
