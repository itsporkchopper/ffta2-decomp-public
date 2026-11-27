#include "types.h"

typedef struct { u8 pad[0x24]; u8 f24; u8 f25; u8 pad2[0x1084 - 0x26]; u32 n; u32 e[1][2]; } S;

extern S *gBattleCurrentUnitAiRuntime;
extern void Array_SortRecordsWithWorkspace(void *tmp, void *base, u32 size, u32 n, void *cmp);
extern s32 Battle_CompareAiPositionCandidates(void *a, void *b);

void Battle_SortAiPositionCandidates(S *s, u8 a, u8 b)
{
    u8 tmp[0x68];
    s->f24 = a;
    s->f25 = b;
    Array_SortRecordsWithWorkspace(tmp, gBattleCurrentUnitAiRuntime->e, 8, gBattleCurrentUnitAiRuntime->n, Battle_CompareAiPositionCandidates);
}
