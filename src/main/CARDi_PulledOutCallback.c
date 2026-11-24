#include "types.h"
extern struct { u32 f0; u32 (*f4)(void); } gCardPulledOutState;
extern void CARD_TerminateForPulledOut(void);
extern void OS_Terminate(void);
void CARDi_PulledOutCallback(u32 a, u32 b) {
    u32 r;
    u32 t = b & 0x3f;
    if (t == 0x11) {
        r = gCardPulledOutState.f0;
        if (r != 0) return;
        r = 1;
        gCardPulledOutState.f0 = r;
        if (gCardPulledOutState.f4 != 0) {
            r = gCardPulledOutState.f4();
        }
        if (r == 0) return;
        CARD_TerminateForPulledOut();
    } else {
        OS_Terminate();
    }
}
