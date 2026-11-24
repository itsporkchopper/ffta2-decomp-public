#include "types.h"
#pragma opt_common_subs off

typedef struct Req Req;
struct Req {
    u32 (*f0)(Req *);
    void (*f1)(Req *);
    u32 r;
    u32 pad[6];
};

typedef struct Obj {
    u8 pad[0xc0];
    Req *c0;
} Obj;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void OS_SleepThread(u32 n);
extern void OS_ExitThread(void);
extern struct { u32 a; u8 pad[0x22]; u8 b; } gCtrdgTaskWorkPointer;

void CTRDGi_TaskThread(Obj *self)
{
    Req req;
    u32 s;
    void (*f1)(Req *);
    for (;;) {
        MI_CpuFill8(&req, 0, 0x24);
        s = OS_DisableInterrupts();
        if (self->c0 == 0) {
            do {
                OS_SleepThread(0);
            } while (self->c0 == 0);
        }
        req = *self->c0;
        OS_RestoreInterrupts(s);
        if (req.f0 != 0) {
            req.r = req.f0(&req);
        }
        s = OS_DisableInterrupts();
        f1 = req.f1;
        gCtrdgTaskWorkPointer.b = 0;
        if (f1 != 0) {
            f1(&req);
        }
        if (gCtrdgTaskWorkPointer.a == 0) break;
        self->c0 = 0;
        OS_RestoreInterrupts(s);
    }
    OS_ExitThread();
}
