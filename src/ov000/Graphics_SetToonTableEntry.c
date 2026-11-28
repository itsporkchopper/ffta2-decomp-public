#include "types.h"
extern u16 gGraphicsToonTable[];
void Graphics_SetToonTableEntry(u32 i, u16 toonTableEntry)
{
    gGraphicsToonTable[i] = toonTableEntry;
}
