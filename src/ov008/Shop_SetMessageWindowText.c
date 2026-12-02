#include "types.h"

extern void Obj_ClearWindowTextById(u32 objectId);
extern void Msg_CopyRecord(u32 messageId, void *recordOut);
extern void Obj_SetWindowTextById(u32 objectId, void *textInputAddress);

void Shop_SetMessageWindowText(u32 *p, u32 messageId)
{
    u32 buf[4];
    Obj_ClearWindowTextById(*p);
    Msg_CopyRecord(messageId, buf);
    Obj_SetWindowTextById(*p, buf);
}
