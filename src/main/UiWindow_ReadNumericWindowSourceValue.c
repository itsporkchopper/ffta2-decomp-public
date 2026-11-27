#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
u32 UiWindow_ReadNumericWindowSourceValue(u8 *o) {
    switch (*(s32 *)(o + 0x84)) {
    case 0: return *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc);
    case 2: return *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0);
    default: return *(u32 *)(o + 0x88);
    }
}
