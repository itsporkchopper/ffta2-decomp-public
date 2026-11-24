#include "types.h"
extern u32 SND_IsFinishedCommandTag(u32);
extern u32 SND_RecvCommandReply(u32);
extern void SndCommand_RequestProcessing(void);
void SND_WaitForCommandProc(u32 n) {
    if (SND_IsFinishedCommandTag(n)) return;
    while (SND_RecvCommandReply(0) != 0) {}
    if (SND_IsFinishedCommandTag(n)) return;
    SndCommand_RequestProcessing();
    if (SND_IsFinishedCommandTag(n)) return;
    do {
        SND_RecvCommandReply(1);
    } while (SND_IsFinishedCommandTag(n) == 0);
}
