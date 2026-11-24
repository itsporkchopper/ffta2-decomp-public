#include "types.h"

extern void EfxPool_StartSequence(void);

void EfxPool_StartSequenceThunk(void)
{
    EfxPool_StartSequence();
}
