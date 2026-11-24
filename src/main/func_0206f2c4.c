#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 func_0206f140(s32 a);
extern void *func_02042798(void *a);
extern void MI_CpuCopy8(void *a, void *b, s32 c);
extern void Mem_Free(void *p);
extern void *ScriptVm_CalcContextSize(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ScriptVm_BindProgram(void *a, void *b, s32 c, void *d);
extern void ScriptVm_PrepareEntryCall(void *a, void *b, s32 c);
extern void func_0206c69c(void);
extern u8 data_0211c730[];
typedef struct { u8 pad[0x14]; void *f14; s32 f18; u8 pad2[8]; u8 *f24; } O;
void func_0206f2c4(O *o, s32 a)
{
    u8 *g = o->f24;
    void *r5, *r4;
    r5 = func_02042798((void *)func_0206f140(a));
    MI_CpuCopy8(o->f14, r5, o->f18);
    Mem_Free(o->f14);
    o->f14 = 0;
    r4 = ScriptVm_CalcContextSize(0x10, 0x400);
    *(void **)(g + 0xc910) = func_02042798(r4);
    MI_CpuFill8(*(void **)(g + 0xc910), 0, (s32)r4);
    ScriptVm_BindProgram(*(void **)(g + 0xc910), r5, 0x400, func_0206c69c);
    ScriptVm_PrepareEntryCall(*(void **)(g + 0xc910), data_0211c730, 0);
}
