#include "event_script_opcode.h"
extern void WorldMap_StartMusicChangeThunk(s32 musicSelector);
s32 EventScript_OpStartWorldMapMusicChange(EventScriptContext *self, u8 *cmd) {
    WorldMap_StartMusicChangeThunk(cmd[2]);
    return 0x29;
}
