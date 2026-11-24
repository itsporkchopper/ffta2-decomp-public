#include "types.h"
extern u8 *Obj_FindById(s32 id);
extern void func_02056640(u8 *o, u32 i, s32 on);
void Obj_DisableChoiceById(s32 id, u32 i)
{
    u8 *o = Obj_FindById(id);
    if (o == 0) return;
    func_02056640(o, i, 1);
}
