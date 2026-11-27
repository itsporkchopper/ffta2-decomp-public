#include "types.h"
typedef struct N { struct N *next; u8 pad[0xc]; s32 f10; s32 f14; } N;
extern N *Battle_GetCurrentAiActionList(void *);
extern void Battle_NormalizeAiActionCandidateScores(void *);
extern s32 Battle_GetMaxAiActionScoreOrZero(void *);
s32 Battle_PromoteAiActionCandidatesForUnit(void *a, s32 key, s32 flag)
{
    N *n; s32 m; s32 cnt = 0;
    if (flag != 0) Battle_NormalizeAiActionCandidateScores(a);
    m = Battle_GetMaxAiActionScoreOrZero(a); n = Battle_GetCurrentAiActionList(a)->next;
    goto cond;
body:
    if (n->f10 == key && n->f14 > 0) {
        n->f14 = n->f14 + m + 1;
        cnt++;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return cnt;
}
