#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_0211e900;
extern s32 GX_ResetBankForBGExtPltt(void);
void GX_BeginLoadBGExtPltt(void)
{
    s32 v = GX_ResetBankForBGExtPltt();
    data_0211e900.f14 = v;
    switch (v) {
    case 0:
        break;
    case 0x10:
        data_0211e900.f10 = 0x6880000;
        data_0211e900.fc = 0;
        break;
    case 0x40:
        data_0211e900.f10 = 0x6894000;
        data_0211e900.fc = 0x4000;
        break;
    case 0x20:
    case 0x60:
        data_0211e900.f10 = 0x6890000;
        data_0211e900.fc = 0;
        break;
    }
}
