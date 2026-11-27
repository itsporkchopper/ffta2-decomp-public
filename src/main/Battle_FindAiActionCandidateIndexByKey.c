#include "types.h"

extern s32 Battle_FindAiActionCandidateIndex(void *, s32, s32, s32);

s32 Battle_FindAiActionCandidateIndexByKey(void *a, s32 b)
{
    return Battle_FindAiActionCandidateIndex(a, 0, b, -1);
}
