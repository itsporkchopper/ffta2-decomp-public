#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dcc4[];
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
extern void *List_Prepend(void *, void *);
typedef struct { u8 pad[0xc]; s32 fc; void *f10; s16 f14; u8 p[2]; s16 f18; } N;
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_CreateUnitActorAfterimages(S *s)
{
    s32 a, b;
    s32 c;
    N *n;
    u32 sz;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dcc4, &a, &b, &c);
    sz = (b - 1) * 0x54;
    n = Mem_AllocHeap5(sz + 0x70);
    MI_CpuFill8(n, 0, sz + 0x70);
    n->f14 = b;
    n->f10 = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    n->fc = a;
    n->f18 = c;
    w->f11c = List_Prepend(w->f11c, n);
    return 2;
}
