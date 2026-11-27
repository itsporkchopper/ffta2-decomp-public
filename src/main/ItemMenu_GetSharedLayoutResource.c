#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H data_02132410;

u32 ItemMenu_GetSharedLayoutResource(void)
{
    return data_02132410.f4;
}
