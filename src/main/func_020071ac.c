#include "types.h"

typedef struct { u8 pad[0xb4]; void (*cb)(u32); } T;

extern struct { u8 pad[8]; T **cur; } data_0211e9a4;

extern void OS_DisableInterrupts(void);
extern void func_020071e4(void);

void func_020071ac(u32 x)
{
    T *t = *data_0211e9a4.cur;
    void (*cb)(u32) = t->cb;

    if (cb != 0) {
        t->cb = 0;
        cb(x);
        OS_DisableInterrupts();
    }
    func_020071e4();
}
