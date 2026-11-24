#include "types.h"
extern u8 data_0211e0ec[];
extern s32 Obj_GetStateById(s32);
s32 func_020e11c4(void)
{
    return Obj_GetStateById(*(s32 *)(data_0211e0ec + 8));
}
