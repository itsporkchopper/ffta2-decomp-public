#include "types.h"

typedef struct {
    u32 contextCpsr;
    u32 contextR0;
    u8 pad8[0x5c];
    u32 state;
} T;

extern struct { u8 pad[0x1c]; u32 destructorStack; } data_0211e9a4;

extern void func_0200762c(T *, void *, u32);
extern void func_020076fc(T *);
extern void OSi_ExitThread(u32);

void OSi_ExitThread_ArgSpecified(T *thread, u32 arg)
{
    if (data_0211e9a4.destructorStack != 0) {
        func_0200762c(thread, OSi_ExitThread, data_0211e9a4.destructorStack);
        thread->contextR0 = arg;
        thread->contextCpsr |= 0x80;
        thread->state = 1;
        func_020076fc(thread);
    } else {
        OSi_ExitThread(arg);
    }
}
