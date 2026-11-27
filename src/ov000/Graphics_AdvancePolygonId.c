#include "types.h"
extern u8 gGraphicsPolygonIdCounter;
u8 Graphics_AdvancePolygonId(void)
{
    gGraphicsPolygonIdCounter++;
    if (gGraphicsPolygonIdCounter == 0x40) {
        gGraphicsPolygonIdCounter = 0x21;
    }
    return gGraphicsPolygonIdCounter;
}
