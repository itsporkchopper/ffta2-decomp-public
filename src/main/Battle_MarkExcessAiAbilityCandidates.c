#include "types.h"
typedef struct { u8 p[0x10]; u16 h10; u8 p2[6]; u8 b18; u8 b19; u8 b1a; u8 p3; } E;
typedef struct { u8 p[6]; s16 cnt; E e[1]; } G;
extern G *Battle_GetCurrentAiAbilityList(u32 o);
extern s32 Battle_GetAiAbilityCandidateLimit(u32 o);
extern s32 Battle_RandomizeAndSortAiAbilityRecordsForLimit(E *e, s32 n, s32 f);
#pragma opt_strength_reduction off
void Battle_MarkExcessAiAbilityCandidates(u32 o)
{
    G *g = Battle_GetCurrentAiAbilityList(o);
    s16 i = Battle_RandomizeAndSortAiAbilityRecordsForLimit(g->e, g->cnt, Battle_GetAiAbilityCandidateLimit(o));
    goto cond;
body:
    if (g->e[(u32)i].h10 != 0x31f) g->e[(u32)i].b19 = 1;
    i++;
cond:
    if (i < g->cnt) goto body;
}
