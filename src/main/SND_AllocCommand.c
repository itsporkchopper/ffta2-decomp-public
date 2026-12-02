#include "types.h"
extern s32 SndCommand_IsAvailable(void);
extern s32 SndCommand_AllocFreePacket(void);
extern s32 SND_CountWaitingCommand(void);
extern u32 SND_RecvCommandReply(u32);
extern void SND_FlushCommand(u32);
extern void SndCommand_RequestProcessing(void);
u32 SND_AllocCommand(u32 flags) {
    if (SndCommand_IsAvailable() == 0) return 0;
    {
        u32 command = SndCommand_AllocFreePacket();
        if (command != 0) return command;
    }
    if ((flags & 1) == 0) return 0;
    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(0) != 0) {}
        {
            u32 command = SndCommand_AllocFreePacket();
            if (command != 0) return command;
        }
        goto L;
    }
    SND_FlushCommand(1);
L:
    SndCommand_RequestProcessing();
    do {
        SND_RecvCommandReply(1);
    } while (SndCommand_AllocFreePacket() == 0);
}
