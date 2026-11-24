#include "types.h"
extern u8 *Obj_FindById(void);
u32 func_02057344(void)
{
    u8 *o = Obj_FindById();
    return *(u32 *)(o + 0x388);
}
