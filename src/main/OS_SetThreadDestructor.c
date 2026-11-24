#include "types.h"

typedef struct { u8 pad[0xb4]; u32 destructor; } T;

void OS_SetThreadDestructor(T *thread, u32 destructor)
{
    thread->destructor = destructor;
}
