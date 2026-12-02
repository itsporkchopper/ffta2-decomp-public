#include "types.h"

extern void Obj_EnableChoiceById(s32 objectId, u32 i);
extern void Obj_DisableChoiceById(s32 objectId, u32 i);

void UiWindow_SetRequestChoiceEnabled(u8 *o, u32 v, s32 flag)
{
    s32 objectId;
    if (o == 0) return;
    if (o[0x80] != 0x81) return;
    objectId = *(s32 *)(o + 0x100);
    if (objectId == -1) return;
    if (flag != 0) Obj_EnableChoiceById(objectId, v & 0xff);
    else Obj_DisableChoiceById(objectId, v & 0xff);
}
