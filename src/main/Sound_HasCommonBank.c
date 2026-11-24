#include "types.h"
extern u32 gCommonSoundPlayers[];
u32 Sound_HasCommonBank(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        return 1;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
