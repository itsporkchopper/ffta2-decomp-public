#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H data_02132410;

void ItemMenu_SetSharedLayoutResource(u32 a)
{
    data_02132410.f4 = a;
}
