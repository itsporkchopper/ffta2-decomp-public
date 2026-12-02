#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gUiTextureQuestLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x8 .data
// linker-alias: gUiTextureInlineGraphicsLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x10 .data
// linker-alias: gUiTextureTitleVariant2LocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x18 .data
// linker-alias: gUiTextureSaveLoadLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x20 .data
// linker-alias: gUiTextureWindowTitleLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x2c .data
// linker-alias: gUiTextureItemSelectionLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x38 .data
// linker-alias: gUiTextureSignalOverlayLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x44 .data
// linker-alias: gUiTextureReport4BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x50 .data
// linker-alias: gUiTexturePartyMenuEntry4BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x5c .data
// linker-alias: gUiTextureReport8BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x68 .data
// linker-alias: gUiTexturePubMenuLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x74 .data
// linker-alias: gUiTextureBattleClearLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x80 .data
// linker-alias: gUiTextureWindowGaugeLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0x90 .data
// linker-alias: gUiTexturePubMenuVariant2LocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xa0 .data
// linker-alias: gUiTextureCharaMake4BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xb0 .data
// linker-alias: gUiTextureCharaMake8BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xc0 .data
// linker-alias: gUiTextureMiniWorldBackdropLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xd0 .data
// linker-alias: gUiTextureBattleStatusLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xe0 .data
// linker-alias: gUiTextureAuctionFoundation4BitLocalizedNameStorage gUiTextureNameEntryLocalizedNameStorage 0xf4 .data

u8 gUiTextureNameEntryLocalizedNameStorage[264] =
    "name" "\0\0\0\0"
    "quest" "\0\0\0"
    "com_key" "\0"
    "title_2" "\0"
    "Save_Load" "\0\0\0"
    "win_title" "\0\0\0"
    "shop_menu" "\0\0\0"
    "com_signal" "\0\0"
    "report_4bit" "\0"
    "Hensei_4bit" "\0"
    "report_8bit" "\0"
    "pub_pubmenu" "\0"
    "battle_clear" "\0\0\0\0"
    "bt_win_gauge" "\0\0\0\0"
    "pub_pubmenu_2" "\0\0\0"
    "cha_make_4bit" "\0\0\0"
    "cha_make_8bit" "\0\0\0"
    "mini_world_back" "\0"
    "bt_battle_status" "\0\0\0\0"
    "auc_foundation_4bit";
