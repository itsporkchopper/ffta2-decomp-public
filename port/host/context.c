/* Cooperative contexts on arm64 (context.h). */
#include "context.h"

#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "window.h"

struct Context {
    unsigned long long regs[21]; /* x19-x30, sp, d8-d15: context_arm64.S */
    unsigned char *stack;
    size_t stack_size;
    Context *next_free;
    bool pooled;
};

extern void context_switch_raw(unsigned long long *save, const unsigned long long *load);
extern void context_start(void);

static Context first;
static Context *current;

/* Stacks use the window's arena. Keep released stacks ordered by size. */
static khdays_ref stack_next = STACKS + 0x100000; /* the first 1 MB: the host thread's */
static Context *free_stacks;

static Context **free_stack_slot(size_t size)
{
    Context **slot = &free_stacks;
    while (*slot && (*slot)->stack_size < size)
        slot = &(*slot)->next_free;
    return slot;
}

/* the area's end; context_create_top takes stacks from here down */
static khdays_ref stack_limit = STACKS + STACKS_SIZE;

static int stack_has_room(size_t size, size_t page)
{
    size_t available = stack_limit - stack_next;
    return page <= available && size <= available - page;
}

static unsigned char *stack_alloc(size_t size, size_t page)
{
    if (!stack_has_room(size, page)) {
        fprintf(stderr, "context: the window's stack area is full\n");
        abort();
    }
    /* A guard page below each stack stops it from growing into its neighbour. */
    if (mprotect(window_host(stack_next, page), page, PROT_NONE) != 0) {
        perror("context: protect stack guard");
        abort();
    }
    stack_next += (khdays_ref)page;
    unsigned char *p = window_host(stack_next, size);
    stack_next += (khdays_ref)size;
    return p;
}

Context *context_init(void)
{
    current = &first;
    return current;
}

Context *context_current(void)
{
    return current;
}

Context *context_create(void (*entry)(void *), void *arg, size_t stack_size)
{
    const size_t page = (size_t)getpagesize();
    if (!page || page > STACKS_SIZE || !stack_size || stack_size > STACKS_SIZE - page) {
        fprintf(stderr, "context: invalid stack size %zu\n", stack_size);
        abort();
    }
    stack_size = (stack_size + page - 1) / page * page;
    Context **slot = free_stack_slot(stack_size);
    Context *c = *slot;
    if (c && (c->stack_size == stack_size || !stack_has_room(stack_size, page))) {
        *slot = c->next_free;
        c->next_free = NULL;
        c->pooled = false;
    } else {
        c = calloc(1, sizeof *c);
        if (!c) {
            perror("context: allocate");
            abort();
        }
        c->stack = stack_alloc(stack_size, page);
        c->stack_size = stack_size;
    }
    memset(c->regs, 0, sizeof c->regs);
    c->regs[0] = (unsigned long long)entry;      /* x19 */
    c->regs[1] = (unsigned long long)arg;        /* x20 */
    c->regs[11] = (unsigned long long)context_start; /* x30: where the first switch returns */
    c->regs[12] = (unsigned long long)(c->stack + c->stack_size - 16); /* sp */
    return c;
}

Context *context_create_top(void (*entry)(void *), void *arg, size_t stack_size)
{
    const size_t page = (size_t)getpagesize();
    if (!page || !stack_size || stack_size > STACKS_SIZE - page) {
        fprintf(stderr, "context: invalid stack size %zu\n", stack_size);
        abort();
    }
    stack_size = (stack_size + page - 1) / page * page;
    if (!stack_has_room(stack_size, page)) {
        fprintf(stderr, "context: the window's stack area is full\n");
        abort();
    }
    Context *c = calloc(1, sizeof *c);
    if (!c) {
        perror("context: allocate");
        abort();
    }
    stack_limit -= (khdays_ref)stack_size;
    c->stack = window_host(stack_limit, stack_size);
    c->stack_size = stack_size;
    stack_limit -= (khdays_ref)page;
    /* the guard page below it, as stack_alloc gives every stack */
    if (mprotect(window_host(stack_limit, page), page, PROT_NONE) != 0) {
        perror("context: protect stack guard");
        abort();
    }
    c->regs[0] = (unsigned long long)entry;      /* x19 */
    c->regs[1] = (unsigned long long)arg;        /* x20 */
    c->regs[11] = (unsigned long long)context_start; /* x30 */
    c->regs[12] = (unsigned long long)(c->stack + c->stack_size - 16); /* sp */
    return c;
}

/* context_call_apart's context: runs the pending call, then returns to the
 * caller's context; created on first use */
static Context *apart, *apart_caller;
static void (*apart_fn)(void *);
static void *apart_arg;

static void apart_entry(void *unused)
{
    (void)unused;
    for (;;) {
        apart_fn(apart_arg);
        context_switch(apart_caller);
    }
}

void context_call_apart(void (*fn)(void *), void *arg)
{
    if (!apart)
        apart = context_create_top(apart_entry, 0, 0x400000);
    if (current == apart) { /* already apart: a plain call */
        fn(arg);
        return;
    }
    apart_fn = fn;
    apart_arg = arg;
    apart_caller = current;
    context_switch(apart);
}

void context_switch(Context *to)
{
    Context *from = current;
    if (to == from)
        return;
    current = to;
    context_switch_raw(from->regs, to->regs);
}

void context_delete(Context *c)
{
    if (!c || c == current || c == &first || c->pooled)
        return;
    Context **slot = free_stack_slot(c->stack_size);
    c->next_free = *slot;
    *slot = c;
    c->pooled = true;
}

void context_dump_backtrace(const Context *context)
{
    unsigned long long frame = context->regs[10]; /* x29 */
    unsigned long long link = context->regs[11]; /* x30 */
    const uintptr_t stack = (uintptr_t)context->stack;
    for (int depth = 0; depth < 12 && link; depth++) {
        Dl_info info;
        if (dladdr((const void *)(uintptr_t)link, &info) && info.dli_sname)
            fprintf(stderr, "      %s+%llu\n", info.dli_sname, link - (uintptr_t)info.dli_saddr);
        if (!frame)
            break;

        unsigned long long words[2];
        if (!context->stack || frame < stack || frame % _Alignof(unsigned long long) ||
            context->stack_size < sizeof words || frame - stack > context->stack_size - sizeof words ||
            !window_range_accessible(khdays_reference((const void *)(uintptr_t)frame), sizeof words, 0)) {
            fprintf(stderr, "      native frame unavailable at 0x%llx\n", frame);
            break;
        }
        memcpy(words, (const void *)(uintptr_t)frame, sizeof words);
        /* Parent frame records are above their callees on the Arm64 stack. */
        if (words[0] && words[0] <= frame) {
            fprintf(stderr, "      native frame link does not advance from 0x%llx to 0x%llx\n", frame, words[0]);
            break;
        }
        frame = words[0];
        link = words[1];
    }
}
