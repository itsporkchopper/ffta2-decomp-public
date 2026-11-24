#include "types.h"

extern void OS_SpinWait(u32);
extern s32 PM_GetLCDPower(void);
extern void PM_GetBackLight(u32 *, u32 *);
extern void PM_SetBackLight(u32, u32);
extern s32 PM_SetLCDPower(u32);
extern u32 PM_SendUtilityCommandAsync(u32, u32, u32);

u32 PM_ForceToPowerOffAsync(u32 a, u32 b)
{
    u32 x, y;
    OS_SpinWait(0x996a00);
    if (PM_GetLCDPower() != 1) {
        PM_GetBackLight(&x, &y);
        if (x != 0) {
            PM_SetBackLight(0, 0);
        }
        if (y != 0) {
            PM_SetBackLight(1, 0);
        }
        if (PM_SetLCDPower(1) == 0) {
            do {
                OS_SpinWait(0x996a00);
            } while (PM_SetLCDPower(1) == 0);
        }
    }
    return PM_SendUtilityCommandAsync(0xe, a, b);
}
