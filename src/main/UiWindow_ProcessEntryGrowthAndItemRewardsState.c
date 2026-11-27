#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
} Fl;

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 cnt;
    u16 h7e;
    u8 b80;
    u8 b81;
    u16 pad82;
    Fl fl;
    s32 f88;
    s32 f8c;
    s32 f90;
} W;

extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern s32 UiObj_DestroyIfClosed(s32);

s32 UiWindow_ProcessEntryGrowthAndItemRewardsState(W *self)
{
    switch (self->st) {
    case 1:
        if (self->fl.b1 != 0) {
            if (AudioStream_GetVolumePercent() != 0) {
                break;
            }
            *(u32 *)&self->fl &= ~2;
            AudioStream_RequestDrain();
            *(u32 *)&self->fl |= 4;
        }
        if (self->fl.b2 != 0) {
            if (AudioStream_IsDrainComplete() == 0) {
                break;
            }
            AudioStream_Stop();
            *(u32 *)&self->fl &= ~4;
        }
        if (self->fl.b1 != 0) {
            break;
        }
        if (self->fl.b2 != 0) {
            break;
        }
        return 2;
    case 2:
        self->f88 = UiObj_DestroyIfClosed(self->f88);
        if (self->f88 != 0) {
            break;
        }
        return 3;
    case 3:
        if (self->fl.b4 == 0) {
            return 5;
        }
        if (self->cnt != 0) {
            self->cnt--;
        }
        if (self->cnt != 0) {
            break;
        }
        return 4;
    case 4:
        self->f8c = UiObj_DestroyIfClosed(self->f8c);
        if (self->f8c != 0) {
            break;
        }
        return 5;
    case 5:
        return 0x14;
    case 0:
    case 6:
        break;
    }
    return 0;
}
