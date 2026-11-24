#include "types.h"

extern u32 data_02120958;
extern void FSi_InitRom(u32);

void FS_Init(u32 a)
{
    if (data_02120958 == 0) {
        data_02120958 = 1;
        FSi_InitRom(a);
    }
}
