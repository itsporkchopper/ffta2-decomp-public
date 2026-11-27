#include "types.h"
typedef struct N N;
extern N *func_0207b998(u32 a);
extern N *func_0207b9a0(u32 a, N *n);
extern void Battle_MoveUnitDisplacementMarkToFinalStep(N *n);
void Battle_MoveDisplacementMarksToFinalUnitResults(u32 a)
{
    N *n = func_0207b998(a);
    goto cond;
body:
    Battle_MoveUnitDisplacementMarkToFinalStep(n);
    n = func_0207b9a0(a, n);
cond:
    if (n != 0) goto body;
}
