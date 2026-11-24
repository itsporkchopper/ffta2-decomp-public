#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddf8[];
extern s32 BattleScript_CollectFilteredUnits(void *, s32);
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
typedef struct S { u8 pad0[0x208]; s32 f208; u8 pad1[0xc4]; u8 *f2d0; } S;
typedef struct T { u8 pad[0x114]; u16 h114; u8 pad2[0xe]; void *f124; } T;
s32 BattleScriptNative_CreateFilteredUnitList(S *s)
{
    T *t;
    s32 a;
    u32 n;
    t = (T *)s->f2d0;
    ScriptVm_ReadArguments(s, data_0211ddf8, &a);
    s->f208 = BattleScript_CollectFilteredUnits(0, a);
    t->h114 = s->f208;
    n = s->f208 << 2;
    t->f124 = Mem_AllocHeap5(n);
    MI_CpuFill8(t->f124, 0, n);
    BattleScript_CollectFilteredUnits(t->f124, a);
    return 2;
}
