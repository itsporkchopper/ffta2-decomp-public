#include "types.h"
typedef struct { u32 pad0[2]; void (*f8)(u32, u32); u32 *fc; u32 f10; u32 f14; s32 f18; u32 f1c; void (*f20)(void); u32 f24; u32 f4; } GX;
typedef struct { u32 f0; u32 requestLock; void (*completionCallback)(u32, u32); u32 *primaryRequestBuffer; u32 secondaryRequestBufferAddress; u32 callbackArgument; s32 requestSequence; u32 requestStep; void (*interruptCallback)(void); u32 commonResult; } RtcCallbackStateView;
typedef struct { u32 yearBcd : 8; u32 monthBcd : 5; u32 p0 : 3; u32 dayBcd : 6; } RtcRawDateFieldView;
typedef struct { u32 hourBcd : 6; u32 p0 : 2; u32 minuteBcd : 7; u32 p1 : 1; u32 secondBcd : 7; } RtcRawTimeFieldView;
typedef struct { u32 week : 3; u32 p0 : 5; u32 hourBcd : 6; u32 p1 : 2; u32 minuteBcd : 7; } RtcRawAlarmValueView;
typedef struct { u32 p0 : 7; u32 weekEnabled : 1; u32 p1 : 7; u32 hourEnabled : 1; u32 p2 : 7; u32 minuteEnabled : 1; } RtcRawAlarmEnableView;
typedef struct { u16 interruptMode : 4; u16 p0 : 2; u16 alarmTwoEnabled : 1; } RtcRawStatusTwoView;
extern RtcCallbackStateView gRtcInitializedFlag;
extern u32 RTC_ConvertBcdToBinary(u32);
extern u32 RTC_GetDayOfWeek(u32 *);
extern BOOL RTCi_WriteRawStatus2Async(void);
void RtcCommonCallback(u32 fifoTag, u32 fifoData, u32 fifoError) {
    u32 result;
    u32 command;
    u32 pxiResult;
    if (fifoError != 0) {
        if (gRtcInitializedFlag.requestStep != 0) gRtcInitializedFlag.requestStep = 0;
        if (gRtcInitializedFlag.requestLock != 0) gRtcInitializedFlag.requestLock = 0;
        if (gRtcInitializedFlag.completionCallback != 0) {
            void (*completionCallback)(u32, u32) = gRtcInitializedFlag.completionCallback;
            gRtcInitializedFlag.completionCallback = 0;
            completionCallback(6, gRtcInitializedFlag.callbackArgument);
        }
        return;
    }
    command = (u8)((fifoData & 0x7f00) >> 8);
    pxiResult = fifoData & 0xff;
    if (command == 0x30) {
        if (gRtcInitializedFlag.interruptCallback != 0) gRtcInitializedFlag.interruptCallback();
        return;
    }
    if (pxiResult == 0) {
        result = 0;
        switch (gRtcInitializedFlag.requestSequence) {
        case 0: {
            u32 *dateOutput = gRtcInitializedFlag.primaryRequestBuffer;
            dateOutput[0] = RTC_ConvertBcdToBinary(((RtcRawDateFieldView *)0x027ffde8)->yearBcd);
            dateOutput[1] = RTC_ConvertBcdToBinary(((RtcRawDateFieldView *)0x027ffde8)->monthBcd);
            dateOutput[2] = RTC_ConvertBcdToBinary(((RtcRawDateFieldView *)0x027ffde8)->dayBcd);
            dateOutput[3] = RTC_GetDayOfWeek(dateOutput);
            break;
        }
        case 1: {
            u32 *timeOutput = gRtcInitializedFlag.primaryRequestBuffer;
            timeOutput[0] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->hourBcd);
            timeOutput[1] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->minuteBcd);
            timeOutput[2] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->secondBcd);
            break;
        }
        case 2: {
            u32 *p = gRtcInitializedFlag.primaryRequestBuffer;
            p[0] = RTC_ConvertBcdToBinary(*(vu32 *)0x027ffde8 & 0xff);
            p[1] = RTC_ConvertBcdToBinary(((RtcRawDateFieldView *)0x027ffde8)->monthBcd);
            p[2] = RTC_ConvertBcdToBinary(((RtcRawDateFieldView *)0x027ffde8)->dayBcd);
            p[3] = RTC_GetDayOfWeek(p);
            p = (u32 *)gRtcInitializedFlag.secondaryRequestBufferAddress;
            p[0] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->hourBcd);
            p[1] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->minuteBcd);
            p[2] = RTC_ConvertBcdToBinary(((RtcRawTimeFieldView *)0x027ffdec)->secondBcd);
            break;
        }
        case 6: {
            u32 *alarmOneStatusOutput = gRtcInitializedFlag.primaryRequestBuffer;
            switch (((RtcRawStatusTwoView *)0x027ffdea)->interruptMode) {
            case 4: alarmOneStatusOutput[0] = 1; break;
            default: alarmOneStatusOutput[0] = result; break;
            }
            break;
        }
        case 7: {
            u32 *alarmTwoStatusOutput = gRtcInitializedFlag.primaryRequestBuffer;
            if (((RtcRawStatusTwoView *)0x027ffdea)->alarmTwoEnabled) alarmTwoStatusOutput[0] = 1;
            else alarmTwoStatusOutput[0] = result;
            break;
        }
        case 8: {
            u32 *alarmParametersOutput = gRtcInitializedFlag.primaryRequestBuffer;
            alarmParametersOutput[0] = ((RtcRawAlarmValueView *)0x027ffdec)->week;
            alarmParametersOutput[1] = RTC_ConvertBcdToBinary(((RtcRawAlarmValueView *)0x027ffdec)->hourBcd);
            alarmParametersOutput[2] = RTC_ConvertBcdToBinary(((RtcRawAlarmValueView *)0x027ffdec)->minuteBcd);
            alarmParametersOutput[3] = result;
            if (((RtcRawAlarmEnableView *)0x027ffdec)->weekEnabled) alarmParametersOutput[3] += 1;
            if (((RtcRawAlarmEnableView *)0x027ffdec)->hourEnabled) alarmParametersOutput[3] += 2;
            if (((RtcRawAlarmEnableView *)0x027ffdec)->minuteEnabled) alarmParametersOutput[3] += 4;
            break;
        }
        case 9:
            if (gRtcInitializedFlag.requestStep == 0) {
                if (gRtcInitializedFlag.primaryRequestBuffer[0] == 1) {
                    if (((RtcRawStatusTwoView *)0x027ffdea)->interruptMode != 4) {
                        gRtcInitializedFlag.requestStep++;
                        ((RtcRawStatusTwoView *)0x027ffdea)->interruptMode = 4;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcInitializedFlag.requestStep = 0;
                            result = 3;
                        }
                    }
                } else if (((RtcRawStatusTwoView *)0x027ffdea)->interruptMode != 0) {
                    gRtcInitializedFlag.requestStep++;
                    ((RtcRawStatusTwoView *)0x027ffdea)->interruptMode = 0;
                    if (RTCi_WriteRawStatus2Async() == 0) {
                        gRtcInitializedFlag.requestStep = 0;
                        result = 3;
                    }
                }
            } else {
                gRtcInitializedFlag.requestStep = 0;
            }
            break;
        case 10:
            if (gRtcInitializedFlag.requestStep == 0) {
                if (gRtcInitializedFlag.primaryRequestBuffer[0] == 1) {
                    if (!((RtcRawStatusTwoView *)0x027ffdea)->alarmTwoEnabled) {
                        gRtcInitializedFlag.requestStep++;
                        ((RtcRawStatusTwoView *)0x027ffdea)->alarmTwoEnabled = 1;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcInitializedFlag.requestStep = 0;
                            result = 3;
                        }
                    }
                } else if (((RtcRawStatusTwoView *)0x027ffdea)->alarmTwoEnabled) {
                    gRtcInitializedFlag.requestStep++;
                    ((RtcRawStatusTwoView *)0x027ffdea)->alarmTwoEnabled = 0;
                    if (RTCi_WriteRawStatus2Async() == 0) {
                        gRtcInitializedFlag.requestStep = 0;
                        result = 3;
                    }
                }
            } else {
                gRtcInitializedFlag.requestStep = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            gRtcInitializedFlag.requestStep = 0;
            result = 4;
            break;
        }
    } else {
        gRtcInitializedFlag.requestStep = 0;
        switch (pxiResult) {
        case 1: result = 4; break;
        case 2: result = 5; break;
        case 3: result = 1; break;
        case 0:
        case 4:
        default: result = 6; break;
        }
    }
    if (gRtcInitializedFlag.requestStep == 0) {
        void (*completionCallback)(u32, u32);
        if (gRtcInitializedFlag.requestLock != 0) gRtcInitializedFlag.requestLock = 0;
        completionCallback = gRtcInitializedFlag.completionCallback;
        if (completionCallback != 0) {
            gRtcInitializedFlag.completionCallback = 0;
            completionCallback(result, gRtcInitializedFlag.callbackArgument);
        }
    }
}
