#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0xc];
    s32 f10;
    s32 f14;
    s32 f18;
    u32 f1c;
    u32 f20;
    u16 h24;
} N;

extern void *Battle_GetCurrentAiActionList(void *);
extern N *Battle_GetAiActionCandidateByIndex(void *, s32);

s32 Battle_FindAiActionCandidateIndex(void *a, s32 idx, s32 key, s32 key2)
{
    N *n;
    Battle_GetCurrentAiActionList(a);
    n = Battle_GetAiActionCandidateByIndex(a, idx);
    goto cond;
body:
    if (key != 0) {
        if (n->f10 == key) return idx;
    } else if (key2 >= 0) {
        if (n->h24 == key2) return idx;
    }
    n = n->next;
    idx++;
cond:
    if (n != 0) goto body;
    return -1;
}
