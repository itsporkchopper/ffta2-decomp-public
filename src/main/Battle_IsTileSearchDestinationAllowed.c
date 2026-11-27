#include "types.h"
typedef struct { u8 pad[0x10]; u8 w; u8 h; u8 pad2[2]; u8 e[1]; } S;
typedef struct { u16 h0; u8 b2; u8 b3; } E;
extern E *Battle_GetTileSearchNode();
extern s32 Map_IsTileAllowedForMovementProfile();
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindUnitAtTile();
BOOL Battle_IsTileSearchDestinationAllowed(S *s, s32 x, s32 y, u32 h)
{
    E *e;
    if (x < 0 || y < 0 || !(x < s->w && y < s->h)) return 0;
    e = Battle_GetTileSearchNode(s, x, y);
    if (e->h0 > h) return 0;
    if (e->h0 == 0) return 1;
    if (e->b2 == x && e->b3 == y) return 1;
    if (Map_IsTileAllowedForMovementProfile(s->e, (s8)x, (s8)y) == 0) return 0;
    switch ((s32)UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, (u8)x, (u8)y)) {
    default: return 0;
    case 0: return 1;
    }
}
