#include "wireless_wh_system_state.h"
#include "types.h"

u32 sSysState;

void WH_ChangeSysState(s32 a)
{
    sSysState = a;
}
