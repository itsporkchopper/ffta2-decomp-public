#include "types.h"
typedef struct N N;
extern N *func_0207b998(u32 a);
extern N *func_0207b9a0(u32 a, N *n);
extern void func_02076638(N *n);
void Battle_MoveDisplacementMarksToFinalUnitResults(u32 a)
{
    N *n = func_0207b998(a);
    goto cond;
body:
    func_02076638(n);
    n = func_0207b9a0(a, n);
cond:
    if (n != 0) goto body;
}
