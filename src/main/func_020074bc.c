#include "types.h"

typedef struct T {
    u8 pad0[0xb0];
    void *fb0;
} T;

extern struct { u8 pad[8]; T **cur; } data_0211e9a4;

extern void func_020087a0(void *);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void func_020088dc(void *, u64, void *, void *);
extern void OS_SleepThread(void *);
extern void func_02007564();

void func_020074bc(u32 ms)
{
    T *t;
    u8 alarm[0x2c];
    u32 s;

    func_020087a0(alarm);
    t = *data_0211e9a4.cur;
    s = OS_DisableInterrupts();
    t->fb0 = alarm;
    func_020088dc(alarm, ((u64)ms * 0x82ea) >> 6, func_02007564, &t);
    while (t != 0) {
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(s);
}
