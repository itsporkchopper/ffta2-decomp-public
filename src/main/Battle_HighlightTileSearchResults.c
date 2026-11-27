#include "types.h"
typedef struct { u8 pad[0x10]; u8 w; u8 h; } S;
extern void Map_ClearAllTileHighlightCodes(void);
extern s32 Battle_IsTileSearchDestinationAllowed(void *s, u8 x, u8 y, s32 b);
extern void Map_SetTileHighlightCode(u8 x, u8 y, s32 a);
extern void Map_SetTileHighlightDrawingEnabled();
void Battle_HighlightTileSearchResults(S *s, s32 a, s32 b)
{
    s16 x;
    s16 y;
    Map_ClearAllTileHighlightCodes();
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    if (Battle_IsTileSearchDestinationAllowed(s, x, y, b) != 0) Map_SetTileHighlightCode(x, y, a);
    x++;
xcond:
    if (x < s->w) goto xbody;
    y++;
ycond:
    if (y < s->h) goto ybody;
    Map_SetTileHighlightDrawingEnabled(1);
}
