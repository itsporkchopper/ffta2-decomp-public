#include "types.h"

// linker-alias: gMslPrintfNegativeUppercaseInfinityStorage gMslPrintfHexFloatZeroStorage 0x8 .data
// linker-alias: gMslPrintfNegativeLowercaseInfinityStorage gMslPrintfHexFloatZeroStorage 0x10 .data
// linker-alias: gMslPrintfUppercaseInfinity gMslPrintfHexFloatZeroStorage 0x18 .data
// linker-alias: gMslPrintfLowercaseInfinity gMslPrintfHexFloatZeroStorage 0x1c .data
// linker-alias: gMslPrintfNegativeUppercaseNaNStorage gMslPrintfHexFloatZeroStorage 0x20 .data
// linker-alias: gMslPrintfNegativeLowercaseNaNStorage gMslPrintfHexFloatZeroStorage 0x28 .data
// linker-alias: gMslPrintfUppercaseNaN gMslPrintfHexFloatZeroStorage 0x30 .data
// linker-alias: gMslPrintfLowercaseNaN gMslPrintfHexFloatZeroStorage 0x34 .data
// linker-alias: gMslPrintfWideEmptyStorage gMslPrintfHexFloatZeroStorage 0x38 .data
// linker-alias: gMslPrintfNarrowEmptyStorage gMslPrintfHexFloatZeroStorage 0x3c .data

typedef struct {
    char hexFloatZero[8];
    char negativeUppercaseInfinity[8];
    char negativeLowercaseInfinity[8];
    char uppercaseInfinity[4];
    char lowercaseInfinity[4];
    char negativeUppercaseNaN[8];
    char negativeLowercaseNaN[8];
    char uppercaseNaN[4];
    char lowercaseNaN[4];
    u16 wideEmpty[2];
    char narrowEmpty[4];
} MslPrintfSpecialText;

MslPrintfSpecialText gMslPrintfHexFloatZeroStorage = {
    "0x0p0",
    "-INF",
    "-inf",
    "INF",
    "inf",
    "-NAN",
    "-nan",
    "NAN",
    "nan",
    { 0 },
    "",
};
