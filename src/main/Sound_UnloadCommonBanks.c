#include "types.h"
extern u32 gCommonSoundPlayers[];
extern void SndPlayer_UnloadArchive(u32);
void Sound_UnloadCommonBanks(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && gCommonSoundPlayers[i] != 0) {
        SndPlayer_UnloadArchive(gCommonSoundPlayers[i]);
        gCommonSoundPlayers[i] = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
}
