#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G data_0212ef38;
extern void func_020938d0();
extern void func_020bcae0();
extern void func_020d3b50();
void func_02093b84(s32 a)
{
    func_020938d0();
    data_0212ef38.h20 = 0;
    if (a == 0) return;
    func_020bcae0(0);
    func_020d3b50(0);
}
