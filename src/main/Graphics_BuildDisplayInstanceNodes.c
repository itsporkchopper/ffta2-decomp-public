#include "types.h"
extern u32 Graphics_BuildDisplayInstanceTree(u32 storageCursor, u32 nodeResourceAddress, u32 entryResourceAddress, u32 resourceNodeIndex, u32 initialPaletteDestination, u32 *paletteDestinationEndOut);
void Graphics_BuildDisplayInstanceNodes(u32 *displayInstance, u32 initialPaletteDestination)
{
    u32 paletteDestinationEnd;
    displayInstance[2] = (u32)(displayInstance + 8);
    Graphics_BuildDisplayInstanceTree(displayInstance[2], displayInstance[1], displayInstance[0], 0, initialPaletteDestination, &paletteDestinationEnd);
}
