#include "types.h"

extern s32 func_020f97d8(void);
extern void func_0204a874(s32 a);
extern void func_020f9b58(s32 a);

void func_02041560(void)
{
    if (func_020f97d8() == 0) {
        return;
    }
    func_0204a874(0);
    func_020f9b58(0);
}
