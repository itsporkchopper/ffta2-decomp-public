#include "types.h"

extern void Mem_InitializeDefaultArenaLayout(void);

void Mem_InitializeDefaultHeaps(void)
{
    Mem_InitializeDefaultArenaLayout();
}
