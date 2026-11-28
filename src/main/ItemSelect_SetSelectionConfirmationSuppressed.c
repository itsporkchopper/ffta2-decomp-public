#include "types.h"

extern u8 gItemSelectSelectionConfirmationSuppressedStorage;

void ItemSelect_SetSelectionConfirmationSuppressed(u8 suppressionValue)
{
    gItemSelectSelectionConfirmationSuppressedStorage = suppressionValue;
}
