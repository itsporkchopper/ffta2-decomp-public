#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    struct T *next;
} T;

extern struct { u8 pad[0x2c]; T *threadList; } data_0211e9a4;

T *OS_SelectThread(void)
{
    T *thread = data_0211e9a4.threadList;

    while (thread != 0 && thread->state != 1) {
        thread = thread->next;
    }
    return thread;
}
