#include "types.h"
extern u8 *Obj_FindById(void);
u16 Obj_GetTileTextMessageId(void)
{
    u8 *o = Obj_FindById();
    return *(u16 *)(o + 0x372);
}
