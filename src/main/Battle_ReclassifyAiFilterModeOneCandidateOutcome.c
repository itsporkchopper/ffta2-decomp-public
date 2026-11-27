#include "types.h"
extern s32 func_02066ff4(u32 a);
extern s32 Ability_PassesAiFilterModeOne(u32 a);
extern s16 abs(s16 a);
typedef struct { u8 p0[0x10]; u32 f10; u32 pad; u32 f18; u8 p1c[8]; u16 f24; s16 f26; s16 f28; s16 f2a; } S;

void Battle_ReclassifyAiFilterModeOneCandidateOutcome(u32 a, S *s, s32 c, s32 d)
{
    if (c == 0 || s->f24 == 0xdf) return;
    if (d != 0 && func_02066ff4(s->f10) != 0) return;
    if (Ability_PassesAiFilterModeOne(s->f24) == 0) return;
    if ((s->f18 & 7) != 2) return;
    s->f18 = (s->f18 & ~7) | 1;
    s->f28 = abs(s->f28);
    s->f2a = abs(s->f2a);
}
