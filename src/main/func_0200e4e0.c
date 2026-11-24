#include "types.h"

extern void OS_SpinWait(u32);
extern s32 func_0200e960(void);
extern void PM_GetBackLight(u32 *, u32 *);
extern void PM_SetBackLight(u32, u32);
extern s32 func_0200e940(u32);
extern u32 PM_SendUtilityCommandAsync(u32, u32, u32);

u32 func_0200e4e0(u32 a, u32 b)
{
    u32 x, y;
    OS_SpinWait(0x996a00);
    if (func_0200e960() != 1) {
        PM_GetBackLight(&x, &y);
        if (x != 0) {
            PM_SetBackLight(0, 0);
        }
        if (y != 0) {
            PM_SetBackLight(1, 0);
        }
        if (func_0200e940(1) == 0) {
            do {
                OS_SpinWait(0x996a00);
            } while (func_0200e940(1) == 0);
        }
    }
    return PM_SendUtilityCommandAsync(0xe, a, b);
}
