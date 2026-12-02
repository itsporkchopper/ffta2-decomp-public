#include "types.h"
typedef struct SndStreamView { u8 pad[0x24]; s32 f24_0 : 1; } SndStreamView;
extern void NnsStream_ForceStop(SndStreamView *s);
void NNS_SndStrmStop(SndStreamView *stream)
{
    if (!stream->f24_0) return;
    NnsStream_ForceStop(stream);
}
