#include "types.h"
typedef struct { u32 head; } H;
extern H *Battle_GetCurrentAiAbilityList(u32 o);
extern void List_RemoveAndUpdateHead(H *h, u32 n);
extern void Array_SortRecordsWithWorkspace(void *a, void *b, s32 c, s32 d, u32 e);
extern u32 List_Prepend(u32 a, u32 b);
extern u32 gBattleAiRandomSortComparator[];
void Battle_SortAiAbilityListByMode(u32 o, s32 k)
{
    u32 buf[32];
    u8 tmp[0x64];
    H *h = Battle_GetCurrentAiAbilityList(o);
    s32 n = 0;
    u32 cmp;
    goto c1;
b1:
    buf[n] = h->head;
    List_RemoveAndUpdateHead(h, h->head);
    n++;
c1:
    if (h->head != 0) goto b1;
    cmp = gBattleAiRandomSortComparator[k];
    Array_SortRecordsWithWorkspace(tmp, buf, 4, n, cmp);
    n--;
    goto c2;
b2:
    h->head = List_Prepend(h->head, buf[n]);
    n--;
c2:
    if (n >= 0) goto b2;
}
