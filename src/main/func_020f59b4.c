#include "types.h"
extern s32 SaveData_GetFlag(u32);
extern s32 func_020f4f08(u32);
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
extern u8 *func_020f21b8(u32);
void func_020f59b4(u32 x)
{
    if (x >= 0x200) {
        return;
    }
    if (SaveData_GetFlag((u16)(x + 0x2e0)) == 0) {
        return;
    }
    if (func_020f4f08(x) != 9) {
        return;
    }
    MenuWidget_TransitionEntryState(x, 0xd, 0);
    func_020f21b8(x)[1] = 0;
}
