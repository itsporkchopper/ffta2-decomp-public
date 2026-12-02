#include "types.h"

// linker-alias: gWeatherDstFileNameFmt gMapBackgroundPathFmt 0x14 .data
// linker-alias: gScene3DWeatherTextureNameFormatStorage gMapBackgroundPathFmt 0x2c .data
// linker-alias: gWeatherBinFileNameFmt gMapBackgroundPathFmt 0x3c .data
// linker-alias: gBackdropBinFileNameFmt gMapBackgroundPathFmt 0x50 .data
// linker-alias: gScene3DWeatherResourceNameFormatStorage gMapBackgroundPathFmt 0x64 .data

u8 gMapBackgroundPathFmt[116] =
    "map/background/%s" "\0\0\0"
    "Weather_%02d_dst.bin" "\0\0\0\0"
    "Weather_%02d" "\0\0\0\0"
    "Weather_%02d.bin" "\0\0\0\0"
    "Backdrop_%02d.bin" "\0\0\0"
    "Weather_%02d";
