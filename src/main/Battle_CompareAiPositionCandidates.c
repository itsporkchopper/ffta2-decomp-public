#include "types.h"

typedef struct { u8 pad[7]; u8 f7; } E;

extern s32 Battle_CompareAiTileCandidatesByPrimaryMode(E *a, E *b);
extern s32 Battle_CompareAiTileCandidatesBySecondaryMode(E *a, E *b);

s32 Battle_CompareAiPositionCandidates(E *a, E *b)
{
    u32 aa, bb;
    s32 r = Battle_CompareAiTileCandidatesByPrimaryMode(a, b);
    if (r == 0) {
        r = Battle_CompareAiTileCandidatesBySecondaryMode(a, b);
    }
    if (r != 0) {
        return r;
    }
    bb = b->f7;
    aa = a->f7;
    if (aa > bb) {
        return -1;
    }
    if (aa < bb) {
        return 1;
    }
    return r;
}
