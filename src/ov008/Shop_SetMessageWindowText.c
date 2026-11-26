#include "types.h"

extern void func_0205384c(u32 a);
extern void Msg_CopyRecord(u32 a, void *b);
extern void func_02053788(u32 a, void *b);

void Shop_SetMessageWindowText(u32 *p, u32 a)
{
    u32 buf[4];
    func_0205384c(*p);
    Msg_CopyRecord(a, buf);
    func_02053788(*p, buf);
}
