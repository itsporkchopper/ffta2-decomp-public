#include "types.h"
extern u32 data_0211e900;
extern u32 GX_ResetBankForSubBGExtPltt(void);
void GXS_BeginLoadBGExtPltt(void)
{
    data_0211e900 = GX_ResetBankForSubBGExtPltt();
}
