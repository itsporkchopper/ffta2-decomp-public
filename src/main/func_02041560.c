#include "types.h"

extern s32 DualScreen3D_IsEnabled(void);
extern void func_0204a874(s32 a);
extern void func_020f9b58(s32 a);

void func_02041560(void)
{
    if (DualScreen3D_IsEnabled() == 0) {
        return;
    }
    func_0204a874(0);
    func_020f9b58(0);
}
