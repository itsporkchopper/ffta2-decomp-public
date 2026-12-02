#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
u32 UiWindow_ReadNumericWindowSourceValue(u8 *numericWindow) {
    switch (*(s32 *)(numericWindow + 0x84)) {
    case 0: return SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
    case 2: return SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->chargeAmount;
    default: return *(u32 *)(numericWindow + 0x88);
    }
}
