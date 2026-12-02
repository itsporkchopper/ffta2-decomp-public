/* Cooperative execution contexts (docs/native/design.md "Runtime: Threads"):
 * the SDK's threads and the game's tasks each run on one, with a stack
 * inside the window so the game's locals are references. Nothing preempts
 * a context; it runs until it switches to another. After khdays-port's
 * port/host/app/context.h; the switch is arm64 (context_arm64.S). */
#ifndef PORT_CONTEXT_H
#define PORT_CONTEXT_H

#include <stddef.h>

typedef struct Context Context;

/* Makes the calling thread the first context. */
Context *context_init(void);
Context *context_current(void);
/* A context that runs entry(arg) on its first switch. Entry must not return.
 * The stack size is rounded up to a host page, with a guard page below it. */
Context *context_create(void (*entry)(void *), void *arg, size_t stack_size);
/* The same, its stack taken from the top of the stack area, apart from
 * the contexts the game creates (their stacks stay where they were). Never
 * deleted. */
Context *context_create_top(void (*entry)(void *), void *arg, size_t stack_size);
/* Calls fn(arg) on a context of its own (context_create_top) and returns.
 * For host work whose amount differs with the run mode: on the calling
 * game context's stack it would leave bytes that game code reading
 * locals it never sets would see (docs/native/design.md "Runtime:
 * Threads"). fn must not switch contexts itself. */
void context_call_apart(void (*fn)(void *), void *arg);
/* Runs `to`; returns when something switches back to this one. */
void context_switch(Context *to);
/* Returns an inactive context to the pool. Ignores contexts already pooled. */
void context_delete(Context *c);

/* Print a suspended context's backtrace using frame records from its stack. */
void context_dump_backtrace(const Context *context);

#endif
