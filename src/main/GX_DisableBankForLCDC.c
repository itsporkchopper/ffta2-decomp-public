#include "types.h"
extern u16 gGXState;
extern u32 disableBankForX_(u16 *);
u32 GX_DisableBankForLCDC(void) {
    return disableBankForX_(&gGXState);
}
