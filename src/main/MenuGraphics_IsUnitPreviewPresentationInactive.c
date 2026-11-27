#include "types.h"
extern struct { u8 pad[0x864]; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } data_02130510;
BOOL MenuGraphics_IsUnitPreviewPresentationInactive(void)
{
    return data_02130510.f8 == 0;
}
