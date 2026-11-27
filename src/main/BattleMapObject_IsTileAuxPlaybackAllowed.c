#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 pad : 9; u32 g : 1; } W;
extern s32 Unit_FindAtTile(u8, u8);
extern s32 Unit_UsesThreeByTwoFootprint(void);
extern s32 SaveData_GetByteVariable(s32);
s32 BattleMapObject_IsTileAuxPlaybackAllowed(W *w)
{
    if (Unit_FindAtTile(w->a, w->b) != 0) {
        if (Unit_UsesThreeByTwoFootprint() != 0) return 0;
    }
    if (w->g == 0) {
        if (SaveData_GetByteVariable(0x171) != 0x2f) goto no;
    }
    return 1;
no:
    return 0;
}
