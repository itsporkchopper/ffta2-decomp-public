#include "types.h"

typedef struct { u32 a; u8 b; } G;
extern G gEfxCommandNextMultiTargetSignalOverrideStorage;

void EfxCommand_ArmNextMultiTargetSignalOverride(u8 v) {
    gEfxCommandNextMultiTargetSignalOverrideStorage.a = 1;
    gEfxCommandNextMultiTargetSignalOverrideStorage.b = v;
}
