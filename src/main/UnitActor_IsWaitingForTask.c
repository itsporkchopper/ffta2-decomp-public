#include "types.h"
typedef struct { u8 p[0x10]; u8 f10; } B;
typedef struct { u8 p[0xc4]; B *fc4; } A;
BOOL UnitActor_IsWaitingForTask(A *a)
{
    if (a->fc4 == 0) return 0;
    return a->fc4->f10 == 7;
}
