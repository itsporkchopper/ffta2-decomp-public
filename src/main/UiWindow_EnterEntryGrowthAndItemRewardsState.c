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

extern const char gUiWindowEntryGrowthLayoutKeyStorage[];
extern const char gUiWindowEntryItemRewardsLayoutKeyStorage[];
extern s32 ResourceLoad_GetFilePayloadByKey(s32, const char *);
extern u16 *SystemData_GetEntryResourceRecord(u16);
extern s32 UiWindow_CreateEntryUnitGrowthResultsWindow(u16, s32, s32, s32, s32, s32);
extern u32 *SaveData_GetSecondaryBlockThunk(void);
extern void MenuWidget_AdjustItemRewardCount(s32);
extern s32 MenuWidget_GetItemRewardCount(void);
extern s32 UiWindow_CreateItemRewardList(s32);
extern void UiObj_RequestDestroy(W *);

void UiWindow_EnterEntryGrowthAndItemRewardsState(W *self, s32 st)
{
    if (self->st == st) {
        return;
    }
    switch (st) {
    case 2: {
        s32 r4;
        s32 r5 = 0;
        r4 = ResourceLoad_GetFilePayloadByKey(self->f90, gUiWindowEntryGrowthLayoutKeyStorage);
        if (self->fl.b3 != 0) {
            r5 = *SystemData_GetEntryResourceRecord(self->h7e);
        }
        self->f88 = UiWindow_CreateEntryUnitGrowthResultsWindow(self->h7e, r5, self->b80, self->b81, 0, r4);
        break;
    }
    case 3: {
        s32 r4 = 0;
        *(u32 *)&self->fl &= ~0x10;
        if (((*SaveData_GetSecondaryBlockThunk() << 23) >> 31) != 0) {
            break;
        }
        switch (self->b80) {
        case 2:
        case 3:
            r4 = 1;
            break;
        }
        if (r4 == 0) {
            break;
        }
        MenuWidget_AdjustItemRewardCount(1);
        if (MenuWidget_GetItemRewardCount() == 0) {
            break;
        }
        *(u32 *)&self->fl |= 0x10;
        self->cnt = 10;
        break;
    }
    case 4:
        self->f8c = UiWindow_CreateItemRewardList(ResourceLoad_GetFilePayloadByKey(self->f90, gUiWindowEntryItemRewardsLayoutKeyStorage));
        break;
    case 5:
        UiObj_RequestDestroy(self);
        break;
    }
    self->st = st;
}
