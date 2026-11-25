#include "types.h"
extern u8 *gWorldMap;
void WorldMap_SetAreaTextureVisible(int a)
{
    gWorldMap[0x8376] = (a == 0);
}
