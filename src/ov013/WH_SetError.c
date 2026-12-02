#include "wireless_wh_system_state.h"
#include "types.h"

extern s32 sErrCode;

void WH_SetError(s32 a)
{
    if (sSysState - 9 > 1) {
        sErrCode = a;
    }
}
