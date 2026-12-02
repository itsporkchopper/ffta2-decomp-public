#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

extern void Graphics_ConvertIndexedPixelData(u8 *, u8 *, s32, s32, u8, u8, u32);

void Graphics_ConvertIndexedImageToTiles(u8 *dst, u8 *src, s32 destinationFormat, s32 sourceFormat, u8 widthPixels, u8 heightPixels, u8 paletteBank)
{
    s32 tilePixelRow;
    u8 tileColumns;
    s32 ry;
    u8 sourceTileBytes;
    s32 tileColumn;
    u8 tileRows;
    u8 destinationTileBytes;
    u8 *destinationTileRowStart;
    u8 *sourceTileRowStart;
    u8 destinationRowBytes;
    u8 sourceRowBytes;
    u8 *destinationTileStart;
    u8 *sourceTileStart;
    tileColumns = widthPixels >> 3;
    tileRows = heightPixels >> 3;
    sourceTileBytes = 0x10;
    destinationTileBytes = (destinationFormat << 5) + 0x20;
    ry = 0;
    goto c1;
b1:
    sourceTileBytes = sourceTileBytes << 1;
    ry++;
c1:
    if (ry < sourceFormat - 2) goto b1;
    destinationRowBytes = destinationTileBytes >> 3;
    sourceRowBytes = sourceTileBytes >> 3;
    ry = 0;
    goto c2;
b2:
    destinationTileRowStart = dst + ry * (destinationTileBytes * tileColumns);
    sourceTileRowStart = src + ry * (sourceTileBytes * tileColumns);
    tileColumn = 0;
    goto c3;
b3:
    destinationTileStart = destinationTileRowStart + destinationTileBytes * tileColumn;
    sourceTileStart = sourceTileRowStart + sourceRowBytes * tileColumn;
    tilePixelRow = 0;
    goto c4;
b4:
    Graphics_ConvertIndexedPixelData(destinationTileStart + destinationRowBytes * tilePixelRow, sourceTileStart + tilePixelRow * (sourceRowBytes * tileColumns), destinationFormat, sourceFormat, destinationRowBytes, sourceRowBytes, paletteBank);
    tilePixelRow++;
c4:
    if (tilePixelRow < 8) goto b4;
    tileColumn++;
c3:
    if (tileColumn < tileColumns) goto b3;
    ry++;
c2:
    if (ry < tileRows) goto b2;
}
