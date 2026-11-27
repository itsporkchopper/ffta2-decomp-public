#include "types.h"

typedef struct T {
    s16 id; s8 st; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20;
    u8 pad24[0x18]; u32 f3c; u8 pad40[0xc]; s32 f4c; s32 f50; u32 f54;
} T;
extern T *gCurrentTask;
extern void Task_InitializeResumeContext(void *p);
extern void Task_ReturnToSchedulerForRestart(void);

void Task_ReplaceFunctionAndRestart(T *t, u32 fn)
{
    if (t->type == 0) {
        t->f10 = fn;
        t->st = 0;
        t->f6 = 0;
        t->f8 = 0;
        t->pause = 0;
        return;
    }
    t->f4c = 1;
    t->f10 = 0;
    t->f1c = fn;
    t->f20 = (u32)t;
    t->f3c = (u32)((u8 *)t + 0x54) + t->f50;
    Task_InitializeResumeContext((u8 *)t + 0x1c);
    t->st = 0;
    t->f6 = 0;
    t->f8 = 0;
    t->pause = 0;
    if (gCurrentTask == t) {
        Task_ReturnToSchedulerForRestart();
    }
}
