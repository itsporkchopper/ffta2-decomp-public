#include "types.h"

extern struct { u8 pad[0x28]; void *cur; } data_0211e9a4;

extern void OS_DisableInterrupts(void);
extern void func_02007150(void *, u32);

void func_02007130(void)
{
    OS_DisableInterrupts();
    func_02007150(data_0211e9a4.cur, 0);
}
