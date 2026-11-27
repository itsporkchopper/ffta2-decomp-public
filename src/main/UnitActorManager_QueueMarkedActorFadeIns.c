#include "types.h"

typedef struct N {
    struct N *next;
} N;

typedef struct W {
    u8 pad[0x25a0];
    N *head;
} W;

extern s32 UnitActor_IsHideMarked(N *);
extern void *UnitActor_GetUnit(N *);
extern s32 Unit_TestFlag(void *, s32);
extern void UnitActor_SetAlpha(N *, s32);
extern void UnitActor_SetVisible(N *, s32);
extern void UnitActor_SetHideMark(N *, s32);
extern void UnitActor_QueueFade(W *, N *, s32, s32);

void UnitActorManager_QueueMarkedActorFadeIns(W *w)
{
    s32 z = 0;
    N *p = w->head;
    goto lc;
lb:
    if (UnitActor_IsHideMarked(p) != 0 && Unit_TestFlag(UnitActor_GetUnit(p), 0xe) == 0) {
        UnitActor_SetAlpha(p, z);
        UnitActor_SetVisible(p, 1);
        UnitActor_SetHideMark(p, 0);
        UnitActor_QueueFade(w, p, 0x10, 0);
    }
    p = p->next;
lc:
    if (p != 0) goto lb;
}
