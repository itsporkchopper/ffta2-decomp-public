#include "types.h"
extern void func_020f21b8();
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
void func_020f5950(u32 x)
{
    func_020f21b8();
    MenuWidget_TransitionEntryState(x, 0xe, 0);
}
