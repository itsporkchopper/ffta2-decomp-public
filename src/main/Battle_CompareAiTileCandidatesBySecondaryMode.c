#include "types.h"

typedef struct { u8 pad[0x24]; u8 f24; u8 f25; } S;

extern S *data_02131168;
extern s32 Battle_CompareAiTileCandidatesByMode(void *a, void *b, u32 mode, S *s);

s32 Battle_CompareAiTileCandidatesBySecondaryMode(void *a, void *b)
{
    return Battle_CompareAiTileCandidatesByMode(a, b, data_02131168->f25, data_02131168);
}
