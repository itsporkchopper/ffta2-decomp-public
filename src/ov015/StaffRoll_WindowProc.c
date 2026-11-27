#include "types.h"

typedef struct { u32 soundPlayer; u32 b; u32 c; u32 d; } StaffRollContextAccess;
typedef struct {
    u8 pad0[0x44];
    u32 f44;
    u8 pad1[0x7c - 0x48];
    u32 backTexture;
    u32 pageTexture;
    s32 updateCounter;
    s32 holdCountdown;
    s32 phaseCountdown;
    s8 drawRampValue;
    s8 phase;
    s8 sequenceIndex;
    s8 sequenceLimit;
} StaffRollWindowAccess;
typedef struct { s32 type; u32 backTexture; u32 initialTexture; } StaffRollMessageAccess;

extern StaffRollContextAccess gStaffRoll;
extern s32 gStaffRollFirstPageFadeInUpdateThreshold[];
extern s32 gStaffRollLaterPageTimingThresholdsAndStopSentinel[];
extern u8 gStaffRollTextureNameFormat[];

extern void UiObj_SetRect(StaffRollWindowAccess *self, s32 a, s32 b, s32 c, s32 d);
extern void SndPlayer_Start(u32 a, s32 b);
extern void Graphics_RequestScreenFadeFromFlags(s32 a, s32 b, s32 c);
extern void UiObj_ShowTree(StaffRollWindowAccess *self);
extern void OS_SPrintf(void *buf, void *fmt, s32 n);
extern void UiTexture_Release(u32 a);
extern u32 UiTexture_GetOrLoad(s32 a, void *b, s32 c, s32 d);
extern s32 UiTexture_IsLoadRequestInactive(u32 a);
extern void SndPlayer_FadeVolume(u32 a, s32 b, s32 c);
extern void UiObj_RequestDestroy(StaffRollWindowAccess *self);
extern void UiTexture_DrawIndexedRect(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
extern void UiTexture_DrawFullTexture(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
extern s32 Stub_ReturnZero(StaffRollWindowAccess *self, s32 a);

s32 StaffRoll_WindowProc(StaffRollWindowAccess *self, StaffRollMessageAccess *msg)
{
    switch (msg->type) {
    case 1: {
        s32 i;
        self->backTexture = msg->backTexture;
        self->pageTexture = msg->initialTexture;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        SndPlayer_Start(gStaffRoll.soundPlayer, 0);
        Graphics_RequestScreenFadeFromFlags(0x20, 0x3c, 0);
        self->drawRampValue = 0;
        self->phase = 0;
        self->sequenceIndex = 0;
        self->updateCounter = 0;
        i = 0;
        goto cond;
    body:
        if (gStaffRollFirstPageFadeInUpdateThreshold[i] >= gStaffRollLaterPageTimingThresholdsAndStopSentinel[i]) {
            self->sequenceLimit = i;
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
        self->updateCounter++;
        switch (self->phase) {
        case 0:
            if (self->updateCounter < gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex]) break;
            self->phase = 1;
            self->holdCountdown = gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex + 1] - gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex] - 0x86;
            self->phaseCountdown = 0x40;
            self->sequenceIndex = self->sequenceIndex + 1;
            break;
        case 1:
            if (self->drawRampValue < 0x1f) self->drawRampValue = self->drawRampValue + 1;
            if (self->drawRampValue < 0x1f) break;
            self->drawRampValue = 0x1f;
            self->phase = 2;
            break;
        case 2:
            if (self->holdCountdown > 0) self->holdCountdown = self->holdCountdown - 1;
            if (self->holdCountdown <= 0) self->phase = 3;
            break;
        case 3:
            if (self->drawRampValue > 0) self->drawRampValue = self->drawRampValue - 1;
            if (self->drawRampValue > 0) break;
            self->drawRampValue = 0;
            if (self->sequenceIndex >= self->sequenceLimit) self->phase = 6;
            else self->phase = 4;
            break;
        case 4: {
            u8 textureName[0x20];
            OS_SPrintf(textureName, gStaffRollTextureNameFormat, self->sequenceIndex + 1);
            UiTexture_Release(self->pageTexture);
            self->pageTexture = UiTexture_GetOrLoad(0, textureName, 1, 0);
            self->phase = 5;
            break;
        }
        case 5:
            if (self->phaseCountdown > 0) self->phaseCountdown = self->phaseCountdown - 1;
            if (self->phaseCountdown > 0) break;
            if (UiTexture_IsLoadRequestInactive(self->pageTexture) != 0) self->phase = 0;
            break;
        case 6:
            UiTexture_Release(self->pageTexture);
            self->phaseCountdown = 0x3c;
            SndPlayer_FadeVolume(gStaffRoll.soundPlayer, 0x3c, 0);
            Graphics_RequestScreenFadeFromFlags(0x21, 0x3c, 0);
            self->phase = 7;
            break;
        case 7:
            if (self->phaseCountdown > 0) self->phaseCountdown = self->phaseCountdown - 1;
            if (self->phaseCountdown > 0) break;
            UiObj_RequestDestroy(self);
            break;
        }
        break;
    case 11: {
        u32 r5 = self->f44;
        if (self->backTexture != 0) {
            UiTexture_DrawIndexedRect(self->backTexture, 0, 0, 0, 0, 0, 0x1c, r5);
        }
        if (self->pageTexture != 0 && self->drawRampValue != 0) {
            UiTexture_DrawFullTexture(self->pageTexture, 0, 0, 0, 0, 0x1d, (u8)self->drawRampValue, r5);
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
