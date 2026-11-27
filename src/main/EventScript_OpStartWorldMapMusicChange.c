#include "types.h"
extern void WorldMap_StartMusicChangeThunk(s32 a);
s32 EventScript_OpStartWorldMapMusicChange(u8 *self, u8 *cmd) {
    WorldMap_StartMusicChangeThunk(cmd[2]);
    return 0x29;
}
