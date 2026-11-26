#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(void *);
extern s32 UnitActor_SwitchAnimation(void *, void *, s32, s32, s32, s32, s32);
typedef struct { void (*f[4])(s32); } V;
typedef struct { V *v; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_SetUnitActorDirection(S *s)
{
    s32 a, b;
    W *w;
    void *p;
    u8 *g;
    s32 q;
    w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptSetUnitActorDirectionArgumentFormat, &a, &b);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    for (;;) {
        g = Battle_GetContext();
        q = UnitActor_GetAnimationId(p);
        if (UnitActor_SwitchAnimation(g + 0x1b8 + 0x9c00, p, q, (u8)b, 0, 0, 0) != 0) break;
        w->v->f[3](1);
    }
    return 2;
}
