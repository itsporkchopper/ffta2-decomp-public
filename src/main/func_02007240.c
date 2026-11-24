#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    void *q78;
    u8 pad7c[0x20];
    u32 f9c;
} T;

extern struct { u8 pad[0x28]; T *cur; } data_0211e9a4;

extern u32 OS_DisableInterrupts(void);
extern void func_020071e4(void);
extern void func_020075bc(void);
extern void func_02007a54(T *);
extern void func_020072bc(T *);
extern void func_02006cf8(void *, T *);
extern void func_02006ddc(T *);
extern void OS_WakeupThread(void *);
extern void func_020075f0(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_RescheduleThread(void);

void func_02007240(T *t)
{
    u32 s = OS_DisableInterrupts();

    if (data_0211e9a4.cur == t) {
        func_020071e4();
    }
    func_020075bc();
    func_02007a54(t);
    func_020072bc(t);
    if (t->q78 != 0) {
        func_02006cf8(t->q78, t);
    }
    func_02006ddc(t);
    t->state = 2;
    OS_WakeupThread(&t->f9c);
    func_020075f0();
    OS_RestoreInterrupts(s);
    OS_RescheduleThread();
}
