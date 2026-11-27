#include "types.h"

extern u32 data_02125fdc;

void System_SetBackupInitializationResult(u32 a)
{
    data_02125fdc = a;
}
