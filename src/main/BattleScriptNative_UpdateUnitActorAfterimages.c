#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dcd0[];
extern void *List_FindByKey(void *, s32);
extern void UnitActorAfterimage_Update(void *);
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_UpdateUnitActorAfterimages(S *s)
{
    s32 a, b;
    W *w = s->f2d0;
    void *p;
    ScriptVm_ReadArguments(s, data_0211dcd0, &a, &b);
    p = List_FindByKey(w->f11c, a);
    if (b == 0) UnitActorAfterimage_Update(p);
    return 2;
}
