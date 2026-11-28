#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_BuildUnitOrderWithDefaultCost(u32 *, u32, u32, u32);
s32 ScriptBuiltin_GetFirstOrderedUnit(void *vmContext, u32 functionId)
{
    u8 *self = vmContext;
    u32 v;
    *(u32 *)(self + 0x208) = *(u32 *)(Battle_GetContext() + 0xc380);
    if (*(u32 *)(self + 0x208) == 0) {
        Battle_BuildUnitOrderWithDefaultCost(&v, 0, 1, 0);
        *(u32 *)(self + 0x208) = v;
    }
    return 2;
}
