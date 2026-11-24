#include "types.h"
extern u32 gCommonSoundPlayers[];
extern u32 SndPlayer_FinishArchiveLoad(u32);
u32 Sound_FinishCommonBankLoads(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        if (SndPlayer_FinishArchiveLoad(gCommonSoundPlayers[i]) == 0) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    return 1;
}
