#include "save_data.h"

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
    u32 equipmentCostTotal;
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

extern s32 UiWindow_GetNumericWindowStateByKind(s32 a);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void UiWindow_SetNumericWindowImageColors(s32 a, s32 b, s32 c, s32 cornerColorMode);

void ItemMenu_UpdateEquipmentCostColorsTask(u8 *self)
{
    s32 windowState;
    u32 currency;
    for (;;) {
        windowState = UiWindow_GetNumericWindowStateByKind(3);
        if (windowState != 0 && windowState != 1) break;
        (*(void (**)(s32))(self + 0xc))(1);
    }
    currency = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
    if (gItemMenuControlStateStorage.equipmentCostTotal > currency) {
        UiWindow_SetNumericWindowImageColors(3, 0x30, 0x30, 0);
    } else {
        UiWindow_SetNumericWindowImageColors(3, -1, -1, 0);
    }
}
