#include "types.h"
extern s32 SND_CountFreeCommand(void);
extern s32 SND_CountReservedCommand(void);
s32 SND_CountWaitingCommand(void) {
    s32 freeCommandCount = SND_CountFreeCommand();
    return 0x100 - freeCommandCount - SND_CountReservedCommand();
}
