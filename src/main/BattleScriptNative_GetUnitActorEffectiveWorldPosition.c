#include "types.h"
typedef struct { u8 pad[0x14]; u16 x, y, z; } L;
typedef struct { u8 pad[0x70]; L *f70; } O;
extern const char data_0211dbf4[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern O *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_GetWorldPosition(O *, s16 *, s16 *, s16 *);
#pragma opt_propagation off
s32 BattleScriptNative_GetUnitActorEffectiveWorldPosition(void *self)
{
    s32 a, *b, *c, *d;
    s16 p[3];
    O *o;
    L *l;
    ScriptVm_ReadArguments(self, data_0211dbf4, &a, &b, &c, &d);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    l = o->f70;
    if (l == 0) {
        UnitActor_GetWorldPosition(o, &p[0], &p[1], &p[2]);
    } else {
        u16 x = l->x;
        u16 y = l->y;
        p[0] = x;
        p[1] = y;
        p[2] = l->z;
    }
    *b = p[0];
    *c = p[1];
    *d = p[2];
    return 2;
}
