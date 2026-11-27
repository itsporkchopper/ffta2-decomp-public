#include "types.h"
extern u8 *Obj_FindById(s32 id);
extern void Obj_SetChoiceDisabled(u8 *o, u32 i, s32 on);
void Obj_DisableChoiceById(s32 id, u32 i)
{
    u8 *o = Obj_FindById(id);
    if (o == 0) return;
    Obj_SetChoiceDisabled(o, i, 1);
}
