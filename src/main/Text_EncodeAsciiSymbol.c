#include "types.h"
typedef struct { s8 asciiCode; u8 glyphIndex; } TextSymbolMapping;
typedef struct { TextSymbolMapping entries[10]; } TextSymbolMap;
extern const TextSymbolMap gTextAsciiSymbolEncodingMap;
u8 Text_EncodeAsciiSymbol(s32 asciiCode)
{
    s32 i = 0;
    TextSymbolMap symbolMap = gTextAsciiSymbolEncodingMap;
    goto cond;
body:
    if (asciiCode == symbolMap.entries[i].asciiCode) return symbolMap.entries[i].glyphIndex + 1;
    i++;
cond:
    if (symbolMap.entries[i].asciiCode != 0) goto body;
    return 0x74;
}
