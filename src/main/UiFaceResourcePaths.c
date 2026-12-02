// linker-alias: gFaceTextureLoadNameFmt gFaceRomIndexPath 0x1c .data
// linker-alias: gFacePakPath gFaceRomIndexPath 0x28 .data
// linker-alias: gFaceTextureFindNameFmt gFaceRomIndexPath 0x40 .data

char gFaceRomIndexPath[76] =
    "menu/face_rom/face_rom.idx" "\0\0"
    "face%03d" "\0\0\0\0"
    "menu/face_rom/face.pak" "\0\0"
    "face%03d";
