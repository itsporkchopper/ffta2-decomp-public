#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; } O;
extern u8 *Battle_GetContext(void);
extern void Task_Kill(void *);
extern void *ScriptVm_Destroy(void *);
extern void Mem_Free(void *);
void BattleScript_ReleaseRuntime(O *o)
{
    u8 *s;
    void *t;
    s32 v;
    if (o->f8 != 0) Task_Kill(o->f8);
    if (o->f0 != 0) {
        t = ScriptVm_Destroy(o->f0);
        if (t != 0) Mem_Free(t);
    }
    s = Battle_GetContext();
    v = *(s8 *)(s + 0xc93c);
    *(u8 *)(s + 0xc93c) = v - 1;
}
