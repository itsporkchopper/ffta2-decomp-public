#ifndef GX_TEXTURE_LOAD_PAGE_LAYOUT_H
#define GX_TEXTURE_LOAD_PAGE_LAYOUT_H

#include "types.h"

typedef struct {
    u16 firstBankPage;
    u16 secondBankPage;
    u16 firstBlockPageCount;
} GxTextureLoadPageLayout;

extern const GxTextureLoadPageLayout gGxTextureFirstBankPageBaseView[16];

#endif
