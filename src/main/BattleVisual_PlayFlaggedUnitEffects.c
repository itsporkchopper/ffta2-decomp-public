#include "types.h"

typedef struct { u8 pad0[0x10]; void *f10; } Q;
typedef struct { u8 pad0[0x64]; u16 h64; } R;

extern void *Battle_GetPrimaryActionUnitList(u32 s);
extern void *Battle_GetNextActionUnitEntry(u32 s, void *q);
extern void BattleVisual_PlayAnimationAndUnitEffect(void *p, u32 b, u32 c, u32 d);

void BattleVisual_PlayFlaggedUnitEffects(u32 s, u32 d)
{
    R *q = Battle_GetPrimaryActionUnitList(s);
    goto cond;
body:
    if ((q->h64 & 0x200) && ((Q *)q)->f10 != 0) {
        BattleVisual_PlayAnimationAndUnitEffect(((Q *)q)->f10, 3, 0xff, d);
    }
    q = Battle_GetNextActionUnitEntry(s, q);
cond:
    if (q != 0) goto body;
}
