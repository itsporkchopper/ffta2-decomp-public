#include "types.h"
typedef struct { u8 pad[0x10]; u8 widthTiles; u8 heightTiles; } TileSearchRequestPrefixView;
extern void Map_ClearAllTileHighlightCodes(void);
extern s32 Battle_IsTileSearchDestinationAllowed(void *tileSearchRequest, u8 x, u8 y, s32 searchNodeValueLimit);
extern void Map_SetTileHighlightCode(u8 x, u8 y, s32 highlightCode);
extern void Map_SetTileHighlightDrawingEnabled();
void Battle_HighlightTileSearchResults(TileSearchRequestPrefixView *tileSearchRequest, s32 highlightCode, s32 searchNodeValueLimit)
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
    if (Battle_IsTileSearchDestinationAllowed(tileSearchRequest, x, y, searchNodeValueLimit) != 0) Map_SetTileHighlightCode(x, y, highlightCode);
    x++;
xcond:
    if (x < tileSearchRequest->widthTiles) goto xbody;
    y++;
ycond:
    if (y < tileSearchRequest->heightTiles) goto ybody;
    Map_SetTileHighlightDrawingEnabled(1);
}
