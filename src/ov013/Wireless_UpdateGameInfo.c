#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; u16 f6; u8 p8[2]; u16 fa; u8 pc[4]; u32 f10; u8 f14; u8 f15; u16 f16; u32 f18; u32 f1c; } G;
extern G gWirelessSession;
extern struct { u8 p[0x15]; u8 f15; u16 f16; } gWirelessUserGameInfo;

extern void Wireless_NoOpGameInfoCallback(void);
extern void WH_GetBitmap(void);
extern s32 MATH_CountPopulation(void);
extern void WM_SetGameInfo(void *a, void *b, s32 c, s32 d, s32 e, u8 f);

void Wireless_UpdateGameInfo(void *a)
{
    gWirelessUserGameInfo.f16++;
    WH_GetBitmap();
    gWirelessUserGameInfo.f15 = MATH_CountPopulation() - 1;
    WM_SetGameInfo(Wireless_NoOpGameInfoCallback, &gWirelessUserGameInfo, 0x18, 0x400563, gWirelessSession.fa, a != 0);
}
