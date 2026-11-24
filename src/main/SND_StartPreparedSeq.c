#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_StartPreparedSeq(u32 a) {
    PushCommand_impl(3, a, 0, 0, 0);
}
