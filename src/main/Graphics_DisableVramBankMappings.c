#include "types.h"

extern void GX_DisableBankForBG(void);
extern void GX_DisableBankForOBJ(void);
extern void GX_DisableBankForBGExtPltt(void);
extern void GX_DisableBankForOBJExtPltt(void);
extern void GX_DisableBankForTex(void);
extern void GX_DisableBankForTexPltt(void);
extern void GX_DisableBankForClearImage(void);
extern void GX_DisableBankForSubBG(void);
extern void GX_DisableBankForSubOBJ(void);
extern void GX_DisableBankForSubBGExtPltt(void);
extern void GX_DisableBankForSubOBJExtPltt(void);
extern void GX_DisableBankForLCDC(void);

void Graphics_DisableVramBankMappings(void)
{
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForBGExtPltt();
    GX_DisableBankForOBJExtPltt();
    GX_DisableBankForTex();
    GX_DisableBankForTexPltt();
    GX_DisableBankForClearImage();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    GX_DisableBankForSubBGExtPltt();
    GX_DisableBankForSubOBJExtPltt();
    GX_DisableBankForLCDC();
}
