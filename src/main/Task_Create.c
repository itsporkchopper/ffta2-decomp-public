#include "types.h"

typedef struct T {
    s16 id; s8 st; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 f8; u32 fc; u32 f10; struct T *next; u32 f18;
    u32 f1c; struct T *f20; u8 pad24[0x18]; u32 f3c; u8 pad40[4];
    u32 f44; u32 f48; s32 f4c; s32 f50; u32 f54; u32 f58; u32 f5c; u32 f60;
} T;
extern T *gTaskListHead;
extern T *gCurrentTask;
extern T *Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d);
extern void Task_NoopCallback(void);
extern void Task_InitializeResumeContext(void *p);

#pragma opt_propagation off
T *Task_Create(u32 a, u32 fn, s32 stk, s16 id)
{
    T *t;
    T *h;
    T *p;
    T *n;
    s32 sz;
    s32 fl;
    if (stk <= 0) {
        fl = 0;
        sz = (s32)((u8 *)fl + 0x1c - (u8 *)0);
        sz = (sz + 0x1f) & ~0x1f;
        if (sz >= 0) fl = 1;
        if (sz < 0) sz = -sz;
        t = Mem_AllocFromHeap(a, sz, 1, fl);
        t->type = 0;
        t->fc = (u32)Task_NoopCallback;
        t->f10 = fn;
    } else {
        sz = (stk + 0x77) & ~0x1f;
        fl = sz < 0 ? 0 : (sz = sz, 1);
        if (sz < 0) sz = -sz;
        t = Mem_AllocFromHeap(a, sz, 1, fl);
        t->type = 1;
        t->fc = 0x201de9c;
        t->f4c = 1;
        t->f10 = 0;
        t->f44 = 0;
        t->f48 = 0;
        t->f50 = stk;
        t->f54 = 0x12345678;
        t->f58 = 0x23456781;
        t->f5c = 0x34567812;
        t->f60 = 0x45678123;
        t->f1c = fn;
        t->f20 = t;
        t->f3c = (u32)t + 0x54 + stk;
        Task_InitializeResumeContext((u8 *)t + 0x1c);
    }
    t->f18 = (u32)gCurrentTask;
    t->id = id;
    t->st = 0;
    t->next = 0;
    t->f6 = 0;
    t->f8 = 0;
    t->pause = 0;
    t->f5 = 0;
    h = gTaskListHead;
    if (h == 0) {
        gTaskListHead = t;
    } else if (h->id > id) {
        t->next = h;
        gTaskListHead = t;
    } else {
        p = h;
        for (;;) {
            n = p->next;
            if (n == 0) {
                p->next = t;
                break;
            }
            if (n->id > id) {
                p->next = t;
                t->next = n;
                break;
            }
            p = n;
        }
    }
    return t;
}
