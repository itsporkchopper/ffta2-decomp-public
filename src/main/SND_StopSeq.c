#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_StopSeq(u32 a) {
    PushCommand_impl(1, a, 0, 0, 0);
}
