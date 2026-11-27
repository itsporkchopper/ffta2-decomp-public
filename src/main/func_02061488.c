#include "types.h"

extern u8 *Battle_GetContext(void);
extern void Battle_BuildUnitOrder(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void func_02061190(u8 *a, s32 b, s32 c, s32 d);

s32 func_02061488(u8 *o, s32 flag)
{
    if (flag != 0) {
        if (*(s32 *)(Battle_GetContext() + 0xc918) == 0) {
            Battle_BuildUnitOrder(o + 0x25c8, 0, 1, 1, 0, 0, *(u16 *)(o + 0x26ae));
        }
        func_02061190(o + 0x25c8, 0, 0x18, 0);
    } else {
        Battle_BuildUnitOrder(o + 0x25c8, 0, 0x18, 0, 0, 0, *(u16 *)(o + 0x26ae));
    }
    if (*(s32 *)(o + 0x25c8) == 0) return 0;
    return 1;
}
