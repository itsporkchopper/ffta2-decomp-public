#include "types.h"
typedef struct { u32 a[21]; } B;
typedef struct { u32 next, prev, f8; void *self; } N;
void UnitActor_CopyRenderInstance(u8 *actor, N *outInstance)
{
    *(B *)outInstance = *(B *)(actor + 0x1c);
    outInstance->self = outInstance;
    outInstance->f8 = 0;
    outInstance->next = 0;
    outInstance->prev = 0;
}
