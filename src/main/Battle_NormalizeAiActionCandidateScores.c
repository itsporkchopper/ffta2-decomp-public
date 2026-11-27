#include "types.h"

typedef struct N { struct N *next; u8 pad[0x10]; s32 f14; } N;

extern N *Battle_GetCurrentAiActionList(void *);

void Battle_NormalizeAiActionCandidateScores(void *a)
{
    N *n = Battle_GetCurrentAiActionList(a)->next;
    goto cond;
body:
    if (n->f14 < 0) {
        n->f14 = -1;
    } else if (n->f14 > 0) {
        n->f14 = 1;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
