#include "types.h"

extern u32 sSysState;
extern s32 sErrCode;

void WH_SetError(s32 a)
{
    if (sSysState - 9 > 1) {
        sErrCode = a;
    }
}
