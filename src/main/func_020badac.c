#include "types.h"
extern u16 *UnitTemplate_GetData(void);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
u32 func_020badac(void) {
    u16 *p = UnitTemplate_GetData();
    if (p == 0) return 0;
    return Msg_GetString(p[8], 0, 0);
}
