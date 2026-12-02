/* The game's task coroutines (src/main/Task_InitializeResumeContext.s, hand
 * written in the original): Task_RunAll switches into a task with
 * Task_SwitchResumeContext; the task yields back with
 * Task_SaveContextAndYieldToScheduler(frames), whose value the switch
 * returns; a task whose entry returns yields 0 (Task_ResumeTrampolineReturn);
 * Task_ReturnToSchedulerForRestart yields 1 from a task whose context was
 * just initialised again. On the DS the register images live in the task
 * (context + 0x00..0x27: r4-r11, sp, lr) and the stack in its own memory;
 * natively each task is a context (port/host/context.h) with a stack of its
 * own in the window, since native code needs more stack than the DS's. */
#include <stdio.h>
#include <stdlib.h>

#include "hal.h"
#include "context.h"

#define TASK_STACK 0x40000u
#define MAX_TASKS 256

typedef struct {
    khdays_ref ctx;     /* the task's resume context (task + 0x1c) */
    Context *co;        /* its coroutine, 0 until first switched to */
    Context *zombie;    /* an abandoned coroutine still on the stack */
    int switching;      /* a scheduler call still owns this coroutine */
} TaskCo;

static TaskCo tasks[MAX_TASKS];
static Context *scheduler;
static s32 yield_value;

static TaskCo *find(khdays_ref ctx, int add)
{
    TaskCo *empty = 0;
    for (int i = 0; i < MAX_TASKS; i++) {
        if (tasks[i].ctx == ctx)
            return &tasks[i];
        if (!tasks[i].ctx && !empty)
            empty = &tasks[i];
    }
    if (!add)
        return 0;
    if (!empty) {
        fprintf(stderr, "task: more than %d task contexts\n", MAX_TASKS);
        abort();
    }
    empty->ctx = ctx;
    return empty;
}

static void trampoline(void *arg)
{
    TaskCo *t = arg;
    u32 entry = rd32(t->ctx + 0x00); /* r4: the entry point */
    u32 task = rd32(t->ctx + 0x04);  /* r5: the task */
    DS_CALL1(entry, task);
    /* Task_ResumeTrampolineReturn: back to the scheduler with 0 */
    yield_value = 0;
    context_switch(scheduler);
    fprintf(stderr, "task: a finished task was resumed\n");
    abort();
}

static void release_task(TaskCo *task)
{
    context_delete(task->co);
    *task = (TaskCo){0};
}

void Task_InitializeResumeContext(khdays_ref ctx)
{
    TaskCo *t = find(ctx, 0);
    if (!t)
        return;
    if (!t->switching) {
        release_task(t);
    } else if (t->co) {
        t->zombie = t->co;
        t->co = 0;
    }
}

int Task_SwitchResumeContext(khdays_ref save, khdays_ref ctx)
{
    (void)save; /* the scheduler's registers: its own native context */
    TaskCo *t = find(ctx, 1);
    if (!t->co)
        t->co = context_create(trampoline, t, TASK_STACK);
    Context *outer = scheduler;
    int was_switching = t->switching;
    scheduler = context_current();
    t->switching = 1;
    context_switch(t->co);
    scheduler = outer;
    t->switching = was_switching;
    if (!was_switching) {
        context_delete(t->zombie);
        t->zombie = 0;
        if (yield_value <= 0 || !t->co)
            release_task(t);
    }
    return yield_value;
}

void Task_SaveContextAndYieldToScheduler(s32 frames)
{
    yield_value = frames;
    context_switch(scheduler);
}

void Task_ReturnToSchedulerForRestart(void)
{
    yield_value = 1;
    context_switch(scheduler);
    fprintf(stderr, "task: a restarted task's old context was resumed\n");
    abort();
}

/* fn(args[0..3]) on another stack; natively on this one */
u32 Thread_CallOnStackWithArgumentArray(khdays_ref fn, khdays_ref stack_top, khdays_ref args)
{
    (void)stack_top;
    return DS_CALL4(fn, rd32(args), rd32(args + 4), rd32(args + 8), rd32(args + 12));
}
