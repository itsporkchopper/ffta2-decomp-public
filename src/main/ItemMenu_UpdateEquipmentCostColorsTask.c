#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} G;

extern G gItemMenuControlStateStorage;

extern s32 UiWindow_GetNumericWindowStateByKind(s32 a);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void UiWindow_SetNumericWindowImageColors(s32 a, s32 b, s32 c, s32 d);

void ItemMenu_UpdateEquipmentCostColorsTask(u8 *self)
{
    s32 r;
    u32 lim;
    for (;;) {
        r = UiWindow_GetNumericWindowStateByKind(3);
        if (r != 0 && r != 1) break;
        (*(void (**)(s32))(self + 0xc))(1);
    }
    lim = *(u32 *)(SaveData_GetUnitRosterBase() + 0x2000 + 0x5dc);
    if (gItemMenuControlStateStorage.f28 > lim) {
        UiWindow_SetNumericWindowImageColors(3, 0x30, 0x30, 0);
    } else {
        UiWindow_SetNumericWindowImageColors(3, -1, -1, 0);
    }
}
