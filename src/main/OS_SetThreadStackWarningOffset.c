#include "types.h"

typedef struct { u8 pad[0x90]; u8 *stackTop; u32 pad94; u32 stackWarningOffset; } T;

void OS_SetThreadStackWarningOffset(T *thread, u32 offset)
{
    thread->stackWarningOffset = offset;
    if (offset != 0) {
        *(u32 *)(thread->stackTop + offset) = 0x597dfbd9;
    }
}
