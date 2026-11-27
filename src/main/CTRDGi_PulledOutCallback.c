#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 pad10[8]; u32 (*f18)(void); } D;
extern D gCtrdgModuleInfoInitStarted;
extern void CTRDG_TerminateForPulledOut(void);
extern void OS_Terminate(void);
void CTRDGi_PulledOutCallback(u32 a, u32 b) {
    u32 r;
    if ((b & 0x3f) == 0x11) {
        if (gCtrdgModuleInfoInitStarted.fc != 0) return;
        r = 0;
        if (gCtrdgModuleInfoInitStarted.f18 != 0) {
            r = gCtrdgModuleInfoInitStarted.f18();
        }
        if (r != 0) {
            CTRDG_TerminateForPulledOut();
        }
        gCtrdgModuleInfoInitStarted.fc = 1;
    } else {
        OS_Terminate();
    }
}
