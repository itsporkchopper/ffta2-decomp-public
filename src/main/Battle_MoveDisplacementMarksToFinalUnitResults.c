#include "types.h"
typedef struct N N;
extern N *Battle_GetPrimaryActionUnitList(u32 a);
extern N *Battle_GetNextActionUnitEntry(u32 a, N *n);
extern void Battle_MoveUnitDisplacementMarkToFinalStep(N *n);
void Battle_MoveDisplacementMarksToFinalUnitResults(u32 a)
{
    N *n = Battle_GetPrimaryActionUnitList(a);
    goto cond;
body:
    Battle_MoveUnitDisplacementMarkToFinalStep(n);
    n = Battle_GetNextActionUnitEntry(a, n);
cond:
    if (n != 0) goto body;
}
