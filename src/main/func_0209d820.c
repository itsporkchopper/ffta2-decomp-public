#include "types.h"
extern s32 func_0208890c(void);
extern void func_02088994(void);
extern s32 Scene_GetSubmode(void);
extern void func_020ab820(void);
s32 func_0209d820(u32 *o, void *p)
{
    if (func_0208890c() == 0) return 0x10;
    func_02088994();
    if (Scene_GetSubmode() == 8) return 0x10;
    o[7] = (u32)func_020ab820;
    return 0x15;
}
