#include "types.h"
extern struct { u32 f0; u32 f4; } gCtrdgModuleInfoInitStarted;
void CTRDGi_CallbackForSetPhi(void) {
    gCtrdgModuleInfoInitStarted.f4 = 0;
}
