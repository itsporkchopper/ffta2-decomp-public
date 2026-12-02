#include "types.h"

extern u32 PM_SendUtilityCommandAsync(u32, u32, u32);

u32 PMi_SetLEDAsync(u32 ledPattern, u32 completionCallback, u32 callbackArg)
{
    u32 utilityCommand;
    switch (ledPattern) {
    case 1:
        utilityCommand = 1;
        break;
    case 3:
        utilityCommand = 2;
        break;
    case 2:
        utilityCommand = 3;
        break;
    default:
        utilityCommand = 0;
        break;
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(utilityCommand, completionCallback, callbackArg);
}
