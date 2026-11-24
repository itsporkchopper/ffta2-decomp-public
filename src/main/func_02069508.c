#include "types.h"
extern const char data_0211c554[];
extern void func_01ff9218(void *, const char *, ...);
extern void Battle_SetUnitSelectionEnabled(s32 a);
s32 func_02069508(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c554, &a);
    Battle_SetUnitSelectionEnabled(a);
    return 2;
}
