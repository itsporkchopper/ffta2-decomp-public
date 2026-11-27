#include "types.h"
extern u8 *Obj_FindById(s32 id);
u16 Obj_GetLastChoiceKeyMaskById(s32 id)
{
    return *(u16 *)(Obj_FindById(id) + 0x830);
}
