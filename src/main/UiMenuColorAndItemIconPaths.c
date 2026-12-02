// Keep the original string addresses within the contiguous storage.
// linker-alias: gItemIconBhd00Path gMenuColorPath 0x1c .data
// linker-alias: gItemIconBhd01Path gMenuColorPath 0x3c .data
// linker-alias: gItemIconBhd02Path gMenuColorPath 0x5c .data
// linker-alias: gItemIconPakAllocPathFmt gMenuColorPath 0x7c .data
// linker-alias: gItemIconPakReadPathFmt gMenuColorPath 0x9c .data
// linker-alias: gItemIconPakReadOnePathFmt gMenuColorPath 0xbc .data
// linker-alias: gItemIconPalettePath gMenuColorPath 0xdc .data

char gMenuColorPath[248] =
    "menu/dst_bin/menu_color.bin" "\0"
    "menu/icon_rom/itemicon00.bhd" "\0\0\0\0"
    "menu/icon_rom/itemicon01.bhd" "\0\0\0\0"
    "menu/icon_rom/itemicon02.bhd" "\0\0\0\0"
    "menu/icon_rom/itemicon%02d.pak" "\0\0"
    "menu/icon_rom/itemicon%02d.pak" "\0\0"
    "menu/icon_rom/itemicon%02d.pak" "\0\0"
    "menu/icon_rom/itemicon.plt";
