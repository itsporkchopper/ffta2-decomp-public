#include "types.h"
extern u8 Obj_GetChoiceFlags(u8 *o, s32 i);
extern void Obj_SetChoiceFlags(u8 *o, s32 i, u8 v);
void Obj_SetChoiceDisabled(u8 *o, u32 i, s32 on)
{
    u8 v;
    if (o[0x68c] <= i) {
        i = (o[0x68c] - 1) & 0xff;
    }
    v = Obj_GetChoiceFlags(o, i);
    if (on) v |= 1; else v &= ~1;
    Obj_SetChoiceFlags(o, i, v);
}
