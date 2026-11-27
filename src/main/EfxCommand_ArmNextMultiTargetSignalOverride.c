#include "types.h"

typedef struct { u32 a; u8 b; } G;
extern G data_02128f24;

void EfxCommand_ArmNextMultiTargetSignalOverride(u8 v) {
    data_02128f24.a = 1;
    data_02128f24.b = v;
}
