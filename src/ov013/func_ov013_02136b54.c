#include "types.h"

extern u32 data_ov013_021381dc;
extern void func_0200eac4(void);
extern s32 func_0200eba4(u32 *p);

u16 func_ov013_02136b54(void)
{
    u32 t[3];

    if (data_ov013_021381dc == 0x10000) {
        func_0200eac4();
        if (func_0200eba4(t) == 0) {
            data_ov013_021381dc = (u16)(t[2] + (t[1] << 8));
        }
    }
    data_ov013_021381dc = (u16)(data_ov013_021381dc + 1);
    return data_ov013_021381dc;
}
