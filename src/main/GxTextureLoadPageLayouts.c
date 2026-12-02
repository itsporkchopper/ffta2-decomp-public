#include "gx_texture_load_page_layout.h"

#define BANK_A_PAGE (0x06800000 >> 12)
#define BANK_B_PAGE (0x06820000 >> 12)
#define BANK_C_PAGE (0x06840000 >> 12)
#define BANK_D_PAGE (0x06860000 >> 12)
#define BANK_A_PAGE_COUNT (0x00020000 >> 12)
#define BANK_B_PAGE_COUNT (0x00020000 >> 12)

// linker-alias: gGxTextureSecondBankPageBaseView gGxTextureFirstBankPageBaseView 2 .rodata
// linker-alias: gGxTextureFirstBlockPageCountView gGxTextureFirstBankPageBaseView 4 .rodata
const GxTextureLoadPageLayout gGxTextureFirstBankPageBaseView[16] = {
    { 0, 0, 0 },
    { BANK_A_PAGE, 0, 0 },
    { BANK_B_PAGE, 0, 0 },
    { BANK_A_PAGE, 0, 0 },
    { BANK_C_PAGE, 0, 0 },
    { BANK_A_PAGE, BANK_C_PAGE, BANK_A_PAGE_COUNT },
    { BANK_B_PAGE, 0, 0 },
    { BANK_A_PAGE, 0, 0 },
    { BANK_D_PAGE, 0, 0 },
    { BANK_A_PAGE, BANK_D_PAGE, BANK_A_PAGE_COUNT },
    { BANK_B_PAGE, BANK_D_PAGE, BANK_B_PAGE_COUNT },
    { BANK_A_PAGE, BANK_D_PAGE, BANK_A_PAGE_COUNT + BANK_B_PAGE_COUNT },
    { BANK_C_PAGE, 0, 0 },
    { BANK_A_PAGE, BANK_C_PAGE, BANK_A_PAGE_COUNT },
    { BANK_B_PAGE, 0, 0 },
    { BANK_A_PAGE, 0, 0 },
};
