#include "types.h"

// linker-alias: gEfxAudioMenuCommonArchiveTag gEfxAudioBattleCommonArchiveTag 0x14 .data
// linker-alias: gEfxAudioEventArchivePlaybackTag gEfxAudioBattleCommonArchiveTag 0x28 .data
// linker-alias: gEfxAudioSumnArchivePlaybackTag gEfxAudioBattleCommonArchiveTag 0x30 .data

u8 gEfxAudioBattleCommonArchiveTag[56] =
    "battle_common.sdat" "\0\0"
    "menu_common.sdat" "\0\0\0\0"
    "event_" "\0\0"
    "sumn_";
