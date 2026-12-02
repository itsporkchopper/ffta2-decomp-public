#include "types.h"

extern u32 PM_SendUtilityCommandAsync(u32, u32, u32);

u32 PM_SetBackLightAsync(u32 lightIndex, u32 enable, u32 callback, u32 callbackArg)
{
    u32 command = 0;
    if (lightIndex == 0) {
        if (enable == 1) {
            command = 6;
        }
        if (enable == 0) {
            command = 7;
        }
    } else if (lightIndex == 1) {
        if (enable == 1) {
            command = 4;
        }
        if (enable == 0) {
            command = 5;
        }
    } else if (lightIndex == 2) {
        if (enable == 1) {
            command = 8;
        }
        if (enable == 0) {
            command = 9;
        }
    }
    if (command == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(command, callback, callbackArg);
}
