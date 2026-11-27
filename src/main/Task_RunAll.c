#include "types.h"

typedef struct T {
    s16 id; s8 st; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 f8; u32 fc; void (*f10)(struct T *); struct T *next; u32 f18;
    u8 ctx[0x28];
    void (*f44)(struct T *); void (*f48)(struct T *); s32 f4c;
} T;
extern T *gTaskListHead;
extern T *gCurrentTask;
extern s32 Task_SwitchResumeContext(void *a, void *b);
extern void Mem_Free(T *t);

#pragma opt_lifetimes off
void Task_RunAll(void)
{
    u8 buf[0x28];
    T *next;
    T *prev;
    s32 run;
    T *t;
    t = gTaskListHead;
    goto c1;
b1:
    run = 1;
    if (t->st != 0) run = 0;
    if (t->pause != 0) run = 0;
    if (run == 0) goto nx;
    switch (t->type) {
    case 0:
        gCurrentTask = t;
        t->f10(t);
        break;
    case 1:
        t->f4c--;
        if (t->f4c > 0) break;
        gCurrentTask = t;
        if (t->f44 != 0) t->f44(t);
        t->f4c = Task_SwitchResumeContext(buf, t->ctx);
        if (t->f4c <= 0) t->st = 1;
        if (t->f48 != 0) t->f48(t);
        break;
    }
nx:
    t = t->next;
c1:
    if (t != 0) goto b1;
    prev = 0;
    t = gTaskListHead;
    gCurrentTask = 0;
    goto c2;
b2:
    if (t->st == 1) {
        if (t == gTaskListHead) {
            next = t->next;
            prev = 0;
            gTaskListHead = next;
        } else {
            prev->next = t->next;
            next = t->next;
        }
        Mem_Free(t);
    } else {
        next = t->next;
        prev = t;
    }
    t = next;
c2:
    if (t != 0) goto b2;
}
