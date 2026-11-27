#include "types.h"

extern s32 Battle_FindAiActionCandidateIndex(void *, s32, s32, s32);

s32 Battle_FindNextAiActionCandidateForUnit(void *a, s32 b, s32 c)
{
    return Battle_FindAiActionCandidateIndex(a, b + 1, c, -1);
}
