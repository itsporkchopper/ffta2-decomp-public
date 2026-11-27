#include "types.h"
extern u16 gGraphicsToonTable[];
void Graphics_SetToonTableEntry(u32 i, u16 v)
{
    gGraphicsToonTable[i] = v;
}
