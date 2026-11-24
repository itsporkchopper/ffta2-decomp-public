#include "types.h"
extern u16 data_0211e8ec;
extern u32 resetBankForX_(u16 *);
u32 GX_ResetBankForTex(void) {
    return resetBankForX_(&data_0211e8ec);
}
