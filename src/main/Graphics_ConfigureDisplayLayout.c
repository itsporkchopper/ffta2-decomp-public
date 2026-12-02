#include "types.h"

typedef struct {
    u32 pad0 : 8;
    u32 vis : 5;
    u32 win : 3;
    u32 rest : 16;
} DisplayControlRegister;

typedef struct {
    u16 priority : 2;
    u16 pad : 4;
    u16 mos : 1;
    u16 rest : 9;
} BackgroundControlRegister;

#define DCA ((volatile DisplayControlRegister *)0x04000000)
#define DCB ((volatile DisplayControlRegister *)0x04001000)
#define BCA(n) ((volatile BackgroundControlRegister *)(0x04000008 + (n) * 2))
#define BCB(n) ((volatile BackgroundControlRegister *)(0x04001008 + (n) * 2))

extern void CallbackQueue_WaitForVBlanks(u32);
extern void Graphics_DisableVramBankMappings(void);
extern void GX_DisableBankForLCDC(void);
extern void GX_SetBankForTex(u32);
extern void GX_SetBankForBG(u32);
extern void GX_SetBankForOBJ(u32);
extern void GX_SetBankForTexPltt(u32);
extern void GX_SetBankForSubBG(u32);
extern void GX_SetBankForSubOBJ(u32);
extern void GX_SetBankForLCDC(u32);
extern void GX_SetGraphicsMode(u32, u32, u32);
extern void GXS_SetGraphicsMode(u32);
extern u32 Scene_GetSubmode(void);
extern void Bg_ConfigureSubLayout(u32);

void Graphics_ConfigureDisplayLayout(u32 layoutMode)
{
    CallbackQueue_WaitForVBlanks(1);
    Graphics_DisableVramBankMappings();
    switch (layoutMode) {
    case 0:
    case 1:
    case 2:
        GX_DisableBankForLCDC();
        GX_SetBankForTex(0xb);
        GX_SetBankForBG(0x10);
        GX_SetBankForOBJ(0x20);
        GX_SetBankForTexPltt(0x40);
        GX_SetBankForSubBG(4);
        GX_SetBankForSubOBJ(0x100);
        GX_SetBankForLCDC(0x80);
        GX_SetGraphicsMode(1, 5, 1);
        {
        volatile DisplayControlRegister *displayControl = DCA;
        volatile BackgroundControlRegister *backgroundControls = BCA(0);
        displayControl->vis = 0x1f;
        displayControl->win = 0;
        backgroundControls[0].priority = 2;
        backgroundControls[0].mos = 0;
        backgroundControls[1].priority = 3;
        backgroundControls[1].mos = 0;
        backgroundControls[2].priority = 0;
        backgroundControls[2].mos = 0;
        backgroundControls[3].priority = 1;
        backgroundControls[3].mos = 0;
        }
        *(vu16 *)0x0400000a &= 0x43;
        GXS_SetGraphicsMode(0);
        {
        volatile DisplayControlRegister *displayControl = DCB;
        volatile BackgroundControlRegister *backgroundControls = BCB(0);
        displayControl->vis = 0x1f;
        displayControl->win = 0;
        backgroundControls[0].priority = 3;
        backgroundControls[0].mos = 0;
        backgroundControls[1].priority = 2;
        backgroundControls[1].mos = 0;
        backgroundControls[2].priority = 1;
        backgroundControls[2].mos = 0;
        backgroundControls[3].priority = 0;
        backgroundControls[3].mos = 0;
        }
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | 0x10;
        *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | 0x10;
        if (layoutMode == 2) {
            Bg_ConfigureSubLayout(4);
            break;
        }
        switch (Scene_GetSubmode()) {
        case 0:
        case 8:
            Bg_ConfigureSubLayout(0);
            break;
        case 1:
            break;
        case 2:
            Bg_ConfigureSubLayout(3);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Bg_ConfigureSubLayout(2);
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        GX_DisableBankForLCDC();
        GX_SetBankForTex(0xb);
        GX_SetBankForBG(0x10);
        GX_SetBankForOBJ(0x20);
        GX_SetBankForTexPltt(0x40);
        GX_SetBankForSubBG(4);
        GX_SetBankForSubOBJ(0x100);
        GX_SetBankForLCDC(0x80);
        GX_SetGraphicsMode(1, 0, 1);
        {
        volatile DisplayControlRegister *displayControl = DCA;
        volatile BackgroundControlRegister *backgroundControls = BCA(0);
        displayControl->vis = 0x1f;
        displayControl->win = 0;
        backgroundControls[0].priority = 2;
        backgroundControls[0].mos = 0;
        backgroundControls[1].priority = 3;
        backgroundControls[1].mos = 0;
        backgroundControls[2].priority = 1;
        backgroundControls[2].mos = 0;
        backgroundControls[3].priority = 0;
        backgroundControls[3].mos = 0;
        }
        *(vu16 *)0x0400000a &= 0x43;
        *(vu16 *)0x0400000c &= 0x43;
        *(vu16 *)0x0400000e &= 0x43;
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | 0x10;
        if (layoutMode == 3 || layoutMode == 8) {
            Bg_ConfigureSubLayout(2);
        } else if (layoutMode == 5) {
            Bg_ConfigureSubLayout(5);
        } else {
            Bg_ConfigureSubLayout(3);
        }
        return;
    }
}
