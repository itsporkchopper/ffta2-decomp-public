// linker-alias: gUiTextureSizeSharedPathFmt gUiTextureSizeLocalizedPathFmt 0x1c .data
// linker-alias: gUiTextureLoadLocalizedPathFmt gUiTextureSizeLocalizedPathFmt 0x34 .data
// linker-alias: gUiTextureLoadSharedPathFmt gUiTextureSizeLocalizedPathFmt 0x50 .data

char gUiTextureSizeLocalizedPathFmt[104] =
    "menu/dst_bin/%s/%s_dst.bin" "\0\0"
    "menu/dst_bin/%s_dst.bin" "\0"
    "menu/dst_bin/%s/%s_dst.bin" "\0\0"
    "menu/dst_bin/%s_dst.bin";
