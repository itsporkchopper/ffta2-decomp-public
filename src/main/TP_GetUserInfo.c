#include "types.h"

typedef struct {
    u8 pad[0x58];
    u16 rawX1, rawY1;
    u8 displayX1, displayY1;
    u16 rawX2, rawY2;
    u8 displayX2, displayY2;
} TouchUserSettingsView;

extern s32 TP_CalcCalibrateParam(u16 *, u32, u32, u32, u32, u32, u32, u32, u32);

u32 TP_GetUserInfo(u16 *calibrationOut)
{
    TouchUserSettingsView *userSettings = (TouchUserSettingsView *)0x27ffc80;
    u32 rawX1 = userSettings->rawX1;
    u32 rawY1 = userSettings->rawY1;
    u32 rawX2 = userSettings->rawX2;
    u32 rawY2 = userSettings->rawY2;
    u32 displayX1 = userSettings->displayX1;
    u32 displayY1 = userSettings->displayY1;
    u32 displayX2 = userSettings->displayX2;
    u32 displayY2 = userSettings->displayY2;
    if ((rawX1 == 0 && rawX2 == 0 && rawY1 == 0 && rawY2 == 0) ||
        TP_CalcCalibrateParam(calibrationOut, rawX1, rawY1, displayX1, displayY1, rawX2, rawY2, displayX2, displayY2) != 0) {
        calibrationOut[0] = 0;
        calibrationOut[1] = 0;
        calibrationOut[2] = 0;
        calibrationOut[3] = 0;
        return 1;
    }
    return 1;
}
