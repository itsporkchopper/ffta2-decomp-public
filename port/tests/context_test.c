/* context_call_apart and context_create_top (port/host/context.h): the
 * call runs on a stack outside its caller's, the caller's stack below its
 * frame is left as it was, a nested call runs in place, and a context
 * created at the top of the stack area moves no later context's stack. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "context.h"
#include "window.h"

static int checks, failures;
#define CHECK(cond)                                                       \
    do {                                                                  \
        checks++;                                                         \
        if (!(cond)) {                                                    \
            failures++;                                                   \
            printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond);         \
        }                                                                 \
    } while (0)

static Context *main_context;
static uintptr_t caller_sp, apart_sp, nested_sp;
static int nested_ran;

static __attribute__((noinline)) uintptr_t sp_here(void)
{
    return (uintptr_t)__builtin_frame_address(0);
}

/* Fills 4 KB of stack with garbage, as host work would. */
static __attribute__((noinline)) void scribble(void)
{
    volatile unsigned char junk[4096];
    for (int i = 0; i < (int)sizeof junk; i++)
        junk[i] = (unsigned char)(0xa5 ^ i);
}

static void nested(void *arg)
{
    (void)arg;
    nested_ran = 1;
    nested_sp = sp_here();
}

static void apart_work(void *arg)
{
    *(int *)arg += 1;
    apart_sp = sp_here();
    scribble();
    context_call_apart(nested, 0); /* already apart: runs here */
}

/* Marks 4 KB below the caller with a pattern, calls apart, and checks the
 * pattern is still there. */
static __attribute__((noinline)) void mark(unsigned char value)
{
    volatile unsigned char area[4096];
    for (int i = 0; i < (int)sizeof area; i++)
        area[i] = value;
}

/* The lowest byte of mark()'s area that differs from VALUE, counted from
 * the area's top (0: none differs). The call into context_call_apart
 * itself pushes its small frames at the top; the work done apart must not
 * reach further. */
static __attribute__((noinline)) int changed_depth(unsigned char value)
{
    volatile unsigned char area[4096]; /* the same frame mark() had */
    for (int i = 0; i < (int)sizeof area; i++)
        if (area[i] != value)
            return (int)sizeof area - i;
    return 0;
}

static uintptr_t first_sp, second_sp;
static void record_first(void *arg) { (void)arg; first_sp = sp_here(); context_switch(main_context); }
static void record_second(void *arg) { (void)arg; second_sp = sp_here(); context_switch(main_context); }

static void game(void *arg)
{
    (void)arg;
    caller_sp = sp_here();
    int calls = 0;
    mark(0x3c);
    context_call_apart(apart_work, &calls);
    CHECK(calls == 1);
    int depth = changed_depth(0x3c);
    printf("context_test: the call's own frames reach %d bytes below the caller\n", depth);
    CHECK(depth <= 256);
    /* the apart stack is not this one (game contexts get 0x10000 here) */
    CHECK(apart_sp > caller_sp + 0x10000 || apart_sp + 0x10000 < caller_sp);
    /* nested ran in place, on the apart stack (a tail call may share the frame) */
    CHECK(nested_ran && nested_sp <= apart_sp && apart_sp - nested_sp < 0x10000);
    /* a second call reuses the same context */
    uintptr_t before = apart_sp;
    mark(0x3c);
    context_call_apart(apart_work, &calls);
    CHECK(calls == 2 && apart_sp == before);
    CHECK(changed_depth(0x3c) <= 256);
    context_switch(main_context);
}

int main(void)
{
    if (window_init() != 0) {
        printf("FAIL window_init\n");
        return 1;
    }
    main_context = context_init();
    /* two contexts in a row, with a top context made between them: the
     * second sits where it would without it */
    Context *a = context_create(record_first, 0, 0x10000);
    context_switch(a);
    Context *top = context_create_top(record_first, 0, 0x10000);
    (void)top;
    Context *b = context_create(record_second, 0, 0x10000);
    context_switch(b);
    CHECK(second_sp > first_sp && second_sp - first_sp == 0x10000 + 0x4000);
    uintptr_t area = (uintptr_t)window_host(STACKS, 0);
    CHECK(second_sp >= area && second_sp < area + STACKS_SIZE);

    Context *g = context_create(game, 0, 0x10000);
    context_switch(g);
    printf("context_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
