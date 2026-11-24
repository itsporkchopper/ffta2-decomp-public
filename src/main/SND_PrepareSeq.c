#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_PrepareSeq(u32 a, u32 b, u32 c, u32 d) {
    PushCommand_impl(2, a, b, c, d);
}
