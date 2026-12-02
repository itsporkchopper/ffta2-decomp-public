// linker-alias: gSoundMenuCommonBankArchiveNameStorage gSoundCommonSdatPathFmt 0x18 .data
// linker-alias: gSoundBattleCommonBankArchiveNameStorage gSoundCommonSdatPathFmt 0x24 .data
// linker-alias: gSoundAlternateMenuBankArchiveNameStorage gSoundCommonSdatPathFmt 0x34 .data
// linker-alias: gSoundAutoLoadCommonBankArchiveNameStorage gSoundCommonSdatPathFmt 0x40 .data

char gSoundCommonSdatPathFmt[76] =
    "sound/common/%s.sdat" "\0\0\0\0"
    "menu_common" "\0"
    "battle_common" "\0\0\0"
    "menu_ext" "\0\0\0\0"
    "menu_hensei";
