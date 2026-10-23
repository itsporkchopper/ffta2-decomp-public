#include "types.h"
extern void func_020917bc();
extern void func_020d3a80();
extern void func_0208ac20();
extern void func_02091ba8();
void func_02093d0c(s32 a)
{
    switch (a) {
    case 1: func_020917bc(4); func_020d3a80(1); break;
    case 2: func_020917bc(5); func_020d3a80(2); break;
    case 3: func_020917bc(6); func_020d3a80(2); break;
    case 4: func_020917bc(6); func_020d3a80(4); break;
    case 6: func_020d3a80(3); break;
    case 7: func_020d3a80(5); break;
    case 5: func_0208ac20(5); func_020917bc(3); func_020d3a80(4); break;
    case 8: func_020d3a80(2); break;
    case 9: func_020d3a80(3); break;
    case 10: func_0208ac20(4); func_020917bc(3); func_020d3a80(7); break;
    default: return;
    }
    func_02091ba8();
}
