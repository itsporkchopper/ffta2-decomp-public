#include "types.h"
extern u8 *Obj_FindById(s32 id);
void func_020566d4(s32 id, u16 v)
{
    *(u16 *)(Obj_FindById(id) + 0x82e) = v;
}
