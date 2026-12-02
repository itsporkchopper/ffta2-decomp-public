#include "types.h"

// linker-alias: gObjListFrameStyleOneTextureNameStorage gObjDefaultListFrameTextureNameStorage 0xc .data
// linker-alias: gObjMirroredListFrameTextureNameStorage gObjDefaultListFrameTextureNameStorage 0x18 .data
// linker-alias: gObjListWindowThreePieceOverlayLoadTextureNameStorage gObjDefaultListFrameTextureNameStorage 0x24 .data
// linker-alias: gObjListWindowTwoPieceOverlayLoadTextureNameStorage gObjDefaultListFrameTextureNameStorage 0x30 .data

u8 gObjDefaultListFrameTextureNameStorage[60] =
    "win_sys_2" "\0\0\0"
    "win_sys_1" "\0\0\0"
    "win_sys_2" "\0\0\0"
    "win_sys_2_1" "\0"
    "com_signal";
