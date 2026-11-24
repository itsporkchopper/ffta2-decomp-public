#include "types.h"

extern u32 SND_RecvCommandReply(u32 a);
extern void func_0201b63c(void);
extern void func_0201bdb4(void);
extern void func_0201d240(void);
extern void SND_FlushCommand(u32 a);

void func_0201b284(void)
{
    while (SND_RecvCommandReply(0) != 0) {
    }
    func_0201b63c();
    func_0201bdb4();
    func_0201d240();
    SND_FlushCommand(0);
}
