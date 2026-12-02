#include "event_script_opcode.h"
#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
s32 EventScript_OpSetSecondarySaveBitFourteen(EventScriptContext *self, u8 *cmd) {
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    secondarySaveBlock->controlFlags.bit14 = 1;
    return 0x10;
}
