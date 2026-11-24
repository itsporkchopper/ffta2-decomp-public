#include "types.h"
extern char abs_0000000e[];

extern void func_02041dd0(s32);
extern void SaveWrite_Main(s32);
extern void func_02041e10(void);

void func_02089578(s32 a)
{
    func_02041dd0((s32)abs_0000000e);
    SaveWrite_Main(a);
    func_02041e10();
}
