#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
typedef struct {
    u8 pad0[0x44];
    u32 f44;
    u8 pad1[0x7c - 0x48];
    u32 f7c;
    u32 f80;
    s32 f84;
    s32 f88;
    s32 f8c;
    s8 f90;
    s8 f91;
    s8 f92;
    s8 f93;
} Self;
typedef struct { s32 type; u32 a; u32 b; } Msg;

extern G gStaffRoll;
extern s32 data_ov015_02133544[];
extern s32 data_ov015_02133548[];
extern u8 gStaffRollTextureNameFormat[];

extern void UiObj_SetRect(Self *self, s32 a, s32 b, s32 c, s32 d);
extern void SndPlayer_Start(u32 a, s32 b);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern void UiObj_ShowTree(Self *self);
extern void OS_SPrintf(void *buf, void *fmt, s32 n);
extern void UiTexture_Release(u32 a);
extern u32 UiTexture_GetOrLoad(s32 a, void *b, s32 c, s32 d);
extern s32 UiTexture_IsLoadRequestInactive(u32 a);
extern void SndPlayer_FadeVolume(u32 a, s32 b, s32 c);
extern void UiObj_RequestDestroy(Self *self);
extern void func_020a4698(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
extern void func_020a4600(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
extern s32 Stub_ReturnZero(Self *self, s32 a);

s32 StaffRoll_WindowProc(Self *self, Msg *msg)
{
    switch (msg->type) {
    case 1: {
        s32 i;
        self->f7c = msg->a;
        self->f80 = msg->b;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        SndPlayer_Start(gStaffRoll.a, 0);
        func_0208a55c(0x20, 0x3c, 0);
        self->f90 = 0;
        self->f91 = 0;
        self->f92 = 0;
        self->f84 = 0;
        i = 0;
        goto cond;
    body:
        if (data_ov015_02133544[i] >= data_ov015_02133548[i]) {
            self->f93 = i;
            goto done;
        }
        i++;
    cond:
        if (i < 0x36) goto body;
    done:
        UiObj_ShowTree(self);
        break;
    }
    case 8:
        self->f84++;
        switch (self->f91) {
        case 0:
            if (self->f84 < data_ov015_02133544[self->f92]) break;
            self->f91 = 1;
            self->f88 = data_ov015_02133544[self->f92 + 1] - data_ov015_02133544[self->f92] - 0x86;
            self->f8c = 0x40;
            self->f92 = self->f92 + 1;
            break;
        case 1:
            if (self->f90 < 0x1f) self->f90 = self->f90 + 1;
            if (self->f90 < 0x1f) break;
            self->f90 = 0x1f;
            self->f91 = 2;
            break;
        case 2:
            if (self->f88 > 0) self->f88 = self->f88 - 1;
            if (self->f88 <= 0) self->f91 = 3;
            break;
        case 3:
            if (self->f90 > 0) self->f90 = self->f90 - 1;
            if (self->f90 > 0) break;
            self->f90 = 0;
            if (self->f92 >= self->f93) self->f91 = 6;
            else self->f91 = 4;
            break;
        case 4: {
            u8 buf[0x20];
            OS_SPrintf(buf, gStaffRollTextureNameFormat, self->f92 + 1);
            UiTexture_Release(self->f80);
            self->f80 = UiTexture_GetOrLoad(0, buf, 1, 0);
            self->f91 = 5;
            break;
        }
        case 5:
            if (self->f8c > 0) self->f8c = self->f8c - 1;
            if (self->f8c > 0) break;
            if (UiTexture_IsLoadRequestInactive(self->f80) != 0) self->f91 = 0;
            break;
        case 6:
            UiTexture_Release(self->f80);
            self->f8c = 0x3c;
            SndPlayer_FadeVolume(gStaffRoll.a, 0x3c, 0);
            func_0208a55c(0x21, 0x3c, 0);
            self->f91 = 7;
            break;
        case 7:
            if (self->f8c > 0) self->f8c = self->f8c - 1;
            if (self->f8c > 0) break;
            UiObj_RequestDestroy(self);
            break;
        }
        break;
    case 11: {
        u32 r5 = self->f44;
        if (self->f7c != 0) {
            func_020a4698(self->f7c, 0, 0, 0, 0, 0, 0x1c, r5);
        }
        if (self->f80 != 0 && self->f90 != 0) {
            func_020a4600(self->f80, 0, 0, 0, 0, 0x1d, (u8)self->f90, r5);
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
