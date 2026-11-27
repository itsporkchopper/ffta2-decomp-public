#include "types.h"

extern void Obj_EnableChoiceById(s32 h, u32 v);
extern void Obj_DisableChoiceById(s32 h, u32 v);

void UiWindow_SetRequestChoiceEnabled(u8 *o, u32 v, s32 flag)
{
    s32 h;
    if (o == 0) return;
    if (o[0x80] != 0x81) return;
    h = *(s32 *)(o + 0x100);
    if (h == -1) return;
    if (flag != 0) Obj_EnableChoiceById(h, v & 0xff);
    else Obj_DisableChoiceById(h, v & 0xff);
}
