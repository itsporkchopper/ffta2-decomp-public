#include "types.h"

typedef struct {
    u8 pad[0x12];
    u8 f12;
    u8 pad2[0x3a];
    u8 flag0 : 1;
} S;

extern S data_ov008_02139b60;

void Shop_SetPreviewIngredientSlot(u8 v)
{
    data_ov008_02139b60.f12 = v;
    data_ov008_02139b60.flag0 = 1;
}
