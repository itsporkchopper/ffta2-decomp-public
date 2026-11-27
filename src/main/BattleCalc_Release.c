#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; u8 pad2[0xa]; s8 f46; } Q;
extern void ScriptVm_Destroy(void);
extern void FileEntry_Close(u32 a);
extern void Mem_Free(u32 a);
extern void BattleScript_ReleaseRuntime(void *a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleCalc_Release(Q *q)
{
    s32 i;
    q->f46 = q->f46 - 1;
    if (q->f46 != 0) return;
    if (q->f38 != 0) ScriptVm_Destroy();
    i = 0;
    goto cond;
body:
    if (q->e[i].a != 0) FileEntry_Close(q->e[i].a);
    if (q->e[i].b != 0) Mem_Free(q->e[i].b);
    i++;
cond:
    if (i < 5) goto body;
    BattleScript_ReleaseRuntime((u8 *)q + 0x28);
    MI_CpuFill8(q, 0, 0x88);
}
