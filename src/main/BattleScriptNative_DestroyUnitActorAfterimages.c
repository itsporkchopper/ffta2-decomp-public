#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dccc[];
extern void *List_FindByKey(void *, s32);
extern void *List_Remove(void *, void *);
extern void UnitActorAfterimage_Destroy(void *);
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_DestroyUnitActorAfterimages(S *s)
{
    s32 a;
    void *p;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dccc, &a);
    p = List_FindByKey(w->f11c, a);
    w->f11c = List_Remove(w->f11c, p);
    UnitActorAfterimage_Destroy(p);
    return 2;
}
