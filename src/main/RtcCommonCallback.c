#include "types.h"
typedef struct { u32 pad0[2]; void (*f8)(u32, u32); u32 *fc; u32 f10; u32 f14; s32 f18; u32 f1c; void (*f20)(void); u32 f24; u32 f4; } GX;
typedef struct { u32 f0; u32 f4; void (*f8)(u32, u32); u32 *fc; u32 f10; u32 f14; s32 f18; u32 f1c; void (*f20)(void); u32 f24; } G;
typedef struct { u32 a : 8; u32 b : 5; u32 p0 : 3; u32 c : 6; } Fa;
typedef struct { u32 a : 6; u32 p0 : 2; u32 b : 7; u32 p1 : 1; u32 c : 7; } Fb;
typedef struct { u32 a : 3; u32 p0 : 5; u32 b : 6; u32 p1 : 2; u32 c : 7; } Fc;
typedef struct { u32 p0 : 7; u32 b7 : 1; u32 p1 : 7; u32 b15 : 1; u32 p2 : 7; u32 b23 : 1; } Fd;
typedef struct { u16 lo : 4; u16 p0 : 2; u16 b6 : 1; } Fe;
extern G data_02120a74;
extern u32 RTC_ConvertBcdToBinary(u32);
extern u32 RTC_GetDayOfWeek(u32 *);
extern BOOL RTCi_WriteRawStatus2Async(void);
void RtcCommonCallback(u32 tag, u32 data, u32 err) {
    u32 res;
    u32 type;
    u32 code;
    if (err != 0) {
        if (data_02120a74.f1c != 0) data_02120a74.f1c = 0;
        if (data_02120a74.f4 != 0) data_02120a74.f4 = 0;
        if (data_02120a74.f8 != 0) {
            void (*cb)(u32, u32) = data_02120a74.f8;
            data_02120a74.f8 = 0;
            cb(6, data_02120a74.f14);
        }
        return;
    }
    type = (u8)((data & 0x7f00) >> 8);
    code = data & 0xff;
    if (type == 0x30) {
        if (data_02120a74.f20 != 0) data_02120a74.f20();
        return;
    }
    if (code == 0) {
        res = 0;
        switch (data_02120a74.f18) {
        case 0: {
            u32 *p = data_02120a74.fc;
            p[0] = RTC_ConvertBcdToBinary(((Fa *)0x027ffde8)->a);
            p[1] = RTC_ConvertBcdToBinary(((Fa *)0x027ffde8)->b);
            p[2] = RTC_ConvertBcdToBinary(((Fa *)0x027ffde8)->c);
            p[3] = RTC_GetDayOfWeek(p);
            break;
        }
        case 1: {
            u32 *p = data_02120a74.fc;
            p[0] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->a);
            p[1] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->b);
            p[2] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->c);
            break;
        }
        case 2: {
            u32 *p = data_02120a74.fc;
            p[0] = RTC_ConvertBcdToBinary(*(vu32 *)0x027ffde8 & 0xff);
            p[1] = RTC_ConvertBcdToBinary(((Fa *)0x027ffde8)->b);
            p[2] = RTC_ConvertBcdToBinary(((Fa *)0x027ffde8)->c);
            p[3] = RTC_GetDayOfWeek(p);
            p = (u32 *)data_02120a74.f10;
            p[0] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->a);
            p[1] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->b);
            p[2] = RTC_ConvertBcdToBinary(((Fb *)0x027ffdec)->c);
            break;
        }
        case 6: {
            u32 *p = data_02120a74.fc;
            switch (((Fe *)0x027ffdea)->lo) {
            case 4: p[0] = 1; break;
            default: p[0] = res; break;
            }
            break;
        }
        case 7: {
            u32 *p = data_02120a74.fc;
            if (((Fe *)0x027ffdea)->b6) p[0] = 1;
            else p[0] = res;
            break;
        }
        case 8: {
            u32 *p = data_02120a74.fc;
            p[0] = ((Fc *)0x027ffdec)->a;
            p[1] = RTC_ConvertBcdToBinary(((Fc *)0x027ffdec)->b);
            p[2] = RTC_ConvertBcdToBinary(((Fc *)0x027ffdec)->c);
            p[3] = res;
            if (((Fd *)0x027ffdec)->b7) p[3] += 1;
            if (((Fd *)0x027ffdec)->b15) p[3] += 2;
            if (((Fd *)0x027ffdec)->b23) p[3] += 4;
            break;
        }
        case 9:
            if (data_02120a74.f1c == 0) {
                if (data_02120a74.fc[0] == 1) {
                    if (((Fe *)0x027ffdea)->lo != 4) {
                        data_02120a74.f1c++;
                        ((Fe *)0x027ffdea)->lo = 4;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_02120a74.f1c = 0;
                            res = 3;
                        }
                    }
                } else if (((Fe *)0x027ffdea)->lo != 0) {
                    data_02120a74.f1c++;
                    ((Fe *)0x027ffdea)->lo = 0;
                    if (RTCi_WriteRawStatus2Async() == 0) {
                        data_02120a74.f1c = 0;
                        res = 3;
                    }
                }
            } else {
                data_02120a74.f1c = 0;
            }
            break;
        case 10:
            if (data_02120a74.f1c == 0) {
                if (data_02120a74.fc[0] == 1) {
                    if (!((Fe *)0x027ffdea)->b6) {
                        data_02120a74.f1c++;
                        ((Fe *)0x027ffdea)->b6 = 1;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            data_02120a74.f1c = 0;
                            res = 3;
                        }
                    }
                } else if (((Fe *)0x027ffdea)->b6) {
                    data_02120a74.f1c++;
                    ((Fe *)0x027ffdea)->b6 = 0;
                    if (RTCi_WriteRawStatus2Async() == 0) {
                        data_02120a74.f1c = 0;
                        res = 3;
                    }
                }
            } else {
                data_02120a74.f1c = 0;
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
            data_02120a74.f1c = 0;
            res = 4;
            break;
        }
    } else {
        data_02120a74.f1c = 0;
        switch (code) {
        case 1: res = 4; break;
        case 2: res = 5; break;
        case 3: res = 1; break;
        case 0:
        case 4:
        default: res = 6; break;
        }
    }
    if (data_02120a74.f1c == 0) {
        void (*cb)(u32, u32);
        if (data_02120a74.f4 != 0) data_02120a74.f4 = 0;
        cb = data_02120a74.f8;
        if (cb != 0) {
            data_02120a74.f8 = 0;
            cb(res, data_02120a74.f14);
        }
    }
}
