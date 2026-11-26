#include "types.h"

typedef struct { u8 pad[0x13c]; u8 *t; } G;
extern G *gWorldMap;
extern s32 SaveData_GetByteVariable(u32 a);
extern s32 SaveData_GetFlag(u16 a);

BOOL WorldMap_HasPendingNodeStateEffects(void)
{
    s32 i;
    u8 *p = gWorldMap->t + SaveData_GetByteVariable(0x16) * 8;
    i = p[1];
    goto test;
body:
    if (SaveData_GetFlag(i + 0x58d) != 0) {
        return 1;
    }
    i++;
test:
    if (i <= p[2]) goto body;
    return 0;
}
