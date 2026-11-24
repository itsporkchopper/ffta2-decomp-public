#include "types.h"

typedef struct N {
    struct N *next;
    void (*fn)(u32);
    u32 arg;
} N;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u32 f8;
    u32 fc;
} O;

typedef struct {
    N *head;
} G;

extern G gMslDestructorChain;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

void FS_EndOverlay(O *o)
{
    for (;;) {
        N *r4 = 0;
        N *r5 = 0;
        u32 r6 = o->f4;
        u32 r7 = r6 + (o->f8 + o->fc);
        u32 s = OS_DisableInterrupts();
        N *ip = 0;
        N *lr = gMslDestructorChain.head;
        N *r8 = lr;

        while (r8 != 0) {
            N *r9;
            u32 r10;
            u32 r3;
            r10 = r8->arg;
            r9 = r8->next;
            r3 = (u32)r8->fn;
            if ((r10 == 0 && r3 >= r6 && r3 < r7) || (r10 >= r6 && r10 < r7)) {
                if (r5 != 0) {
                    r5->next = r8;
                } else {
                    r4 = r8;
                }
                if (lr == r8) {
                    gMslDestructorChain.head = r9;
                    lr = r9;
                }
                r8->next = 0;
                r5 = r8;
                if (ip != 0) {
                    ip->next = r9;
                }
            } else {
                ip = r8;
            }
            r8 = r9;
        }
        OS_RestoreInterrupts(s);
        if (r4 == 0) {
            return;
        }
        do {
            void (*fn)(u32) = r4->fn;
            r5 = r4->next;
            if (fn != 0) {
                fn(r4->arg);
            }
            r4 = r5;
        } while (r5 != 0);
    }
}
