#include "types.h"
typedef struct { u8 pad[0xc000 + 0x90c]; void *f90c; } S;
typedef struct { u8 pad[0x35]; u8 f35; } M;
extern void BattleVisual_BeginPresentationContext(S *, s32, void *);
extern M *func_0207b980(void *);
extern M *func_0207b990(void *, M *);
extern void BattleVisual_RunActionListUnitEffects(S *, M *, s32);
extern void BattleVisual_EndPresentationContext(S *, void *, s32, s32, s32);
void BattleVisual_RunActionListUnitEffectsWithContext(S *s, void *list)
{
    M *m;
    BattleVisual_BeginPresentationContext(s, 0, s->f90c);
    m = func_0207b980(list);
    goto c1;
b1:
    if (m->f35 == 2) {
        BattleVisual_RunActionListUnitEffects(s, m, 1);
    }
    m = func_0207b990(list, m);
c1:
    if (m != 0) goto b1;
    BattleVisual_EndPresentationContext(s, s->f90c, 0, 0, 1);
}
