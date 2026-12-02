#include "types.h"

// linker-alias: gNaShadowPath gNaXLShadowPath 0x14 .data
// linker-alias: gNaSplashPath gNaXLShadowPath 0x28 .data

u8 gNaXLShadowPath[60] =
    "char/NaXLShadow.bin" "\0"
    "char/NaShadow.bin" "\0\0\0"
    "char/NaSplash.bin";
