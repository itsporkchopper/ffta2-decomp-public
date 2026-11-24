#include "types.h"
extern u32 UnitData_GetProperty(u32 a, u32 b, u32 c);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
u32 func_020badd4(u32 x) {
    return Msg_GetString((u16)UnitData_GetProperty(0, x, 0x4d), 0, 0);
}
