#include "types.h"
extern u32 UnitData_GetProperty(u32 a, u32 b, u32 c);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
u32 UnitType_GetNameString(u32 unitType) {
    return Msg_GetString((u16)UnitData_GetProperty(0, unitType, 0x4d), 0, 0);
}
