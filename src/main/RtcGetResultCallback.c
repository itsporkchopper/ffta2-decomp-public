#include "types.h"
extern struct { u32 pad[9]; u32 f24; } data_02120a74;
void RtcGetResultCallback(u32 a) {
    data_02120a74.f24 = a;
}
