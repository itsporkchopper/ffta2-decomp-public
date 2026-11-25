#include "types.h"

typedef struct { u32 f0; u8 f4[4]; u32 f8; u8 pad[0x210]; u32 *f21c; u8 pad2[8]; u32 f228; } S;
typedef struct { u8 pad[0x14]; u16 f14; } R;
extern u32 BattleVisual_GetEffectiveAbilityId(u32 a);
extern R *func_020cb14c(u32 a);
extern void func_020da6a4(void *a, u32 b, u32 c, u32 d);
extern void Task_Resume(u32 a);

void BattleVisual_RunActionScriptTask(u32 *self)
{
    S *s = (S *)self[2];
    R *r = func_020cb14c(BattleVisual_GetEffectiveAbilityId(s->f0));
    func_020da6a4(s->f4, r->f14, s->f21c[2], 0);
    Task_Resume(s->f8);
    *(u32 *)((u8 *)s + 0x224) = 0;
}
