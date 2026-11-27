#include "types.h"

typedef struct { u8 pad[8]; u8 f8; u8 f9; } G;
typedef struct { u32 f0; u32 f4; G *f8; } H;
extern H data_02132400;

void MenuWidget_SetCompositeListView(s32 a, u32 b)
{
    if (data_02132400.f0 == 0) return;
    if (b >= 7) return;
    switch (a) {
    case 2:
        data_02132400.f8->f8 = b;
        break;
    case 5:
        data_02132400.f8->f9 = b;
        break;
    }
}
