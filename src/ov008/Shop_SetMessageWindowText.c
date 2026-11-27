#include "types.h"

extern void Obj_ClearWindowTextById(u32 a);
extern void Msg_CopyRecord(u32 a, void *b);
extern void Obj_SetWindowTextById(u32 a, void *b);

void Shop_SetMessageWindowText(u32 *p, u32 a)
{
    u32 buf[4];
    Obj_ClearWindowTextById(*p);
    Msg_CopyRecord(a, buf);
    Obj_SetWindowTextById(*p, buf);
}
