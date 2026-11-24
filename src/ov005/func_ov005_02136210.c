#include "types.h"

typedef struct S { u8 pad[0x34]; void *p; } S;
extern S *data_ov005_02138dc0;
extern void func_0205384c(void *);
extern void Msg_CopyRecord(u16, void *);
extern void func_02053fdc(void *, s32);
extern void func_02053788(void *, void *);

void func_ov005_02136210(u32 a, s32 b)
{
    u8 buf[16];
    func_0205384c(data_ov005_02138dc0->p);
    Msg_CopyRecord(a, buf);
    func_02053fdc(data_ov005_02138dc0->p, b != 0 ? 1 : 0);
    func_02053788(data_ov005_02138dc0->p, buf);
}
