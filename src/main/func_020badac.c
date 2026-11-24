#include "types.h"
extern u16 *func_020caff0(void);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
u32 func_020badac(void) {
    u16 *p = func_020caff0();
    if (p == 0) return 0;
    return Msg_GetString(p[8], 0, 0);
}
