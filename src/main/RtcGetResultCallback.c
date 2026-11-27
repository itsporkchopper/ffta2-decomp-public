#include "types.h"
extern struct { u32 pad[9]; u32 f24; } gRtcInitializedFlag;
void RtcGetResultCallback(u32 a) {
    gRtcInitializedFlag.f24 = a;
}
