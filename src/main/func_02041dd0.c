#include "types.h"

extern u32 data_0211c114;
extern void func_02041e10(void);
extern void FS_LoadOverlay(u32 a, u32 b);

void func_02041dd0(u32 n)
{
    if (n == -1 || n == data_0211c114) {
        return;
    }
    func_02041e10();
    FS_LoadOverlay(0, n);
    data_0211c114 = n;
}
