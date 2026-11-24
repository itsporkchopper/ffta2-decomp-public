#include "types.h"
extern u8 *Obj_FindById(void);
u16 func_02057330(void)
{
    u8 *o = Obj_FindById();
    return *(u16 *)(o + 0x372);
}
