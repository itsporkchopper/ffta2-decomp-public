#include "types.h"

// linker-alias: gUiScrollbarTextureKeyStorage gObjBouncingMessageMarkerTextureNameStorage 0xc .data
// linker-alias: gObjListWindowThreePieceOverlayDrawTextureNameStorage gObjBouncingMessageMarkerTextureNameStorage 0x18 .data
// linker-alias: gObjListWindowTwoPieceOverlayDrawTextureNameStorage gObjBouncingMessageMarkerTextureNameStorage 0x24 .data
// linker-alias: gObjChoiceIndicatorTextureNameStorage gObjBouncingMessageMarkerTextureNameStorage 0x30 .data
// linker-alias: gObjSideSlidingMessageWindowTextureKeyStorage gObjBouncingMessageMarkerTextureNameStorage 0x3c .data
// linker-alias: gObjStandardFramedWindowTextureNameStorage gObjBouncingMessageMarkerTextureNameStorage 0x48 .data
// linker-alias: gObjFullWidthFramedWindowTextureNameStorage gObjBouncingMessageMarkerTextureNameStorage 0x54 .data

u8 gObjBouncingMessageMarkerTextureNameStorage[96] =
    "win_event" "\0\0\0"
    "com_figure" "\0\0"
    "win_sys_2_1" "\0"
    "com_signal" "\0\0"
    "win_misk" "\0\0\0\0"
    "win_event" "\0\0\0"
    "win_sys_1" "\0\0\0"
    "win_sys_3";
