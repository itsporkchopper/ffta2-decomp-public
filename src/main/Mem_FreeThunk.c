#include "types.h"

extern void Mem_Free(void);

void Mem_FreeThunk(void)
{
    Mem_Free();
}
