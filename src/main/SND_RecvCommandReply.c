#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; s32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern N *const data_0211eda4[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SpinWait(u32);
extern u32 func_0200a618(void);
N *SND_RecvCommandReply(u32 flag) {
    u32 s;
    N *n;
    N *t;
    s32 idx;
    s32 nx;
    N **tb;
    s = OS_DisableInterrupts();
    if (flag & 1) {
        if (data_0211ed80.f4 == func_0200a618()) {
            do {
                OS_RestoreInterrupts(s);
                OS_SpinWait(100);
                s = OS_DisableInterrupts();
            } while (data_0211ed80.f4 == func_0200a618());
        }
    } else {
        if (data_0211ed80.f4 == func_0200a618()) {
            OS_RestoreInterrupts(s);
            return 0;
        }
    }
    idx = data_0211ed80.f14;
    n = data_0211eda4[idx];
    nx = idx + 1;
    data_0211ed80.f14 = nx;
    if (nx > 8) data_0211ed80.f14 = 0;
    t = n;
    if (n->next != 0) {
        do {
            t = t->next;
        } while (t->next != 0);
    }
    if (data_0211ed80.f10 != 0) data_0211ed80.f10->next = n;
    else data_0211ed80.f0 = n;
    data_0211ed80.f10 = t;
    data_0211ed80.f1c = data_0211ed80.f1c - 1;
    data_0211ed80.f4 = data_0211ed80.f4 + 1;
    OS_RestoreInterrupts(s);
    return n;
}
