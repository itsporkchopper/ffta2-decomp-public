#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_SetupChannelPcm(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j) {
    PushCommand_impl(0xe, a | (i << 16), c, f | ((g << 24) | (h << 22)), e | (((d << 26) | (b << 24)) | (j << 16)));
}
