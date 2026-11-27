#include "types.h"

extern u8 data_021325dc;

void ItemSelect_SetSelectionConfirmationSuppressed(u8 v)
{
    data_021325dc = v;
}
