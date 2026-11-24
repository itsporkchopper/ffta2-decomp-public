#include "types.h"
extern u8 *gWorldMap;
BOOL WorldMap_IsMusicChangeComplete(void)
{
    switch (*(u32 *)(gWorldMap + 0x1b8)) { default: return 0; case 0: return 1; }
}
