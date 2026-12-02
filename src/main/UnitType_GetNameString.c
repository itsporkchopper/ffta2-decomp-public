#include "types.h"
extern u32 UnitData_GetProperty(u32 templateIndex, u32 unitTypeIndex, u32 propertyId);
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
u32 UnitType_GetNameString(u32 unitType) {
    return Msg_GetString((u16)UnitData_GetProperty(0, unitType, 0x4d), 0, 0);
}
