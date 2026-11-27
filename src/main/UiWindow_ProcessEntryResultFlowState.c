#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} Fl;

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 cnt;
    u8 b7e;
    u8 b7f;
    u8 pad80[0x10];
    u8 b90;
    u8 pad91[7];
    u16 h98;
    u8 pad9a[3];
    u8 b9d;
    u8 pad9e[6];
    Fl fl;
    s32 fa8;
    s32 fac;
    s32 fb0;
    s32 fb4;
} W;

typedef struct {
    u8 pad[0x2c];
    u8 b2c;
} X;

extern s32 UiObj_DestroyIfClosed(s32);
extern void MenuWidget_SetEntryResultBonusSelector(s32);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);
extern X *SystemData_GetMenuEntryDefinition(u16);
extern void MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(W *);

s32 UiWindow_ProcessEntryResultFlowState(W *self)
{
    switch (self->st) {
    case 2:
        if (self->cnt != 0) {
            self->cnt--;
            return 0;
        }
        if (self->b7f == 0) {
            return 7;
        }
        if (self->fl.b2 != 0) {
            if (self->fl.b1 == 0) {
                self->cnt = 0;
                return 2;
            }
        }
        self->b7e = 0;
        self->b90 = 4;
        return 3;
    case 3:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        if (self->fl.b2 != 0) {
            self->b7e = self->b7f;
        } else {
            self->b7e = self->b7e + 1;
        }
        if (self->b7e < self->b7f) {
            self->cnt = 10;
            return 4;
        }
        if (self->fl.b1 == 0) {
            return 2;
        }
        switch (self->b9d) {
        case 2:
        case 3:
            return 5;
        }
        return 6;
    case 4:
        if (self->cnt == 0) {
            return 3;
        }
        self->cnt--;
        return 0;
    case 5:
        self->fac = UiObj_DestroyIfClosed(self->fac);
        if (self->fac != 0) {
            break;
        }
        return 6;
    case 6:
        MenuWidget_SetEntryResultBonusSelector(0);
        MenuWidget_ApplyEntryGroupResultCountdown(self->h98);
        self->cnt = 0x1e;
        return 2;
    case 7:
        if (self->b7f == 0) {
            return 0x11;
        }
        if (self->cnt != 0) {
            self->cnt--;
            return 0;
        }
        self->b7e = 0;
        self->b90 = 4;
        return 8;
    case 8:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        if (self->cnt != 0) {
            self->cnt--;
        }
        if (self->cnt != 0) {
            break;
        }
        return 9;
    case 9:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        return 0xa;
    case 10:
        self->fb0 = UiObj_DestroyIfClosed(self->fb0);
        if (self->fb0 != 0) {
            break;
        }
        if (self->fl.b2 != 0) {
            self->b7e = self->b7f;
        } else {
            self->b7e = self->b7e + 1;
        }
        if (self->b7e >= self->b7f) {
            return 0xc;
        }
        self->cnt = 10;
        return 0xb;
    case 11:
        if (self->cnt == 0) {
            return 9;
        }
        self->cnt--;
        return 0;
    case 12:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        switch (self->b9d) {
        case 2:
        case 3:
            return 0xd;
        }
        return 0x10;
    case 13:
        self->fac = UiObj_DestroyIfClosed(self->fac);
        if (self->fac != 0) {
            break;
        }
        return 0xe;
    case 14:
        if (self->fl.b3 == 0) {
            return 0x10;
        }
        if (self->cnt != 0) {
            self->cnt--;
        }
        if (self->cnt != 0) {
            break;
        }
        return 0xf;
    case 15:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        return 0x10;
    case 16: {
        X *x = SystemData_GetMenuEntryDefinition(self->h98);
        if (self->fl.b3 != 0) {
            if (x->b2c != 0xff) {
                MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(x->b2c);
            }
        }
        MenuWidget_ApplyEntryGroupResultCountdown(self->h98);
        self->cnt = 0x1e;
        return 7;
    }
    case 17:
        if (self->b7f == 0) {
            return 0x13;
        }
        if (self->cnt == 0) {
            return 0x12;
        }
        self->cnt--;
        return 0;
    case 18:
        self->fa8 = UiObj_DestroyIfClosed(self->fa8);
        if (self->fa8 != 0) {
            break;
        }
        self->cnt = 0x1e;
        return 0x11;
    case 19:
        if (self->fb4 != 0) {
            self->fb4 = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(self->fb4);
        }
        if (self->fb4 == 0) {
            UiObj_RequestDestroy(self);
        }
        return 0x14;
    case 0:
    case 1:
    case 20:
        break;
    }
    return 0;
}
