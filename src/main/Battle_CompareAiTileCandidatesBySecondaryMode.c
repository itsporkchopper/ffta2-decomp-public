#include "types.h"

typedef struct { u8 pad[0x24]; u8 f24; u8 f25; } S;

extern S *data_02131168;
extern s32 func_020c4914(void *a, void *b, u32 mode, S *s);

s32 Battle_CompareAiTileCandidatesBySecondaryMode(void *a, void *b)
{
    return func_020c4914(a, b, data_02131168->f25, data_02131168);
}
