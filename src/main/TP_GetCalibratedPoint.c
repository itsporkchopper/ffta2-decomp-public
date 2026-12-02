#include "types.h"

typedef struct {
    u8 pad[0x34];
    u16 calibrationEnabled;
} T;

typedef struct { u16 a, b; } Pt;

extern T gTouchPanelSdkState;
extern s32 gTouchPanelCalibration[];

void TP_GetCalibratedPoint(s16 *calibratedSampleOut, u16 *rawSample)
{
    s32 *calibration;
    if (gTouchPanelSdkState.calibrationEnabled == 0) {
        *(Pt *)calibratedSampleOut = *(Pt *)rawSample;
        *((Pt *)calibratedSampleOut + 1) = *((Pt *)rawSample + 1);
        return;
    }
    calibration = gTouchPanelCalibration;
    calibratedSampleOut[2] = rawSample[2];
    calibratedSampleOut[3] = rawSample[3];
    if (rawSample[2] == 0) {
        calibratedSampleOut[0] = 0;
        calibratedSampleOut[1] = 0;
        return;
    }
    calibratedSampleOut[0] = (s64)calibration[2] * ((s64)(s32)(rawSample[0] << 2) - calibration[0]) >> 22;
    if (calibratedSampleOut[0] < 0) {
        calibratedSampleOut[0] = 0;
    } else if (calibratedSampleOut[0] > 0xff) {
        calibratedSampleOut[0] = 0xff;
    }
    calibratedSampleOut[1] = (s64)calibration[5] * ((s64)(s32)(rawSample[1] << 2) - calibration[3]) >> 22;
    if (calibratedSampleOut[1] < 0) {
        calibratedSampleOut[1] = 0;
    } else if (calibratedSampleOut[1] > 0xbf) {
        calibratedSampleOut[1] = 0xbf;
    }
}
