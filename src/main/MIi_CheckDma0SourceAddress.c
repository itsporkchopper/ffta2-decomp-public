#include "types.h"
extern void OS_Terminate(void);
void MIi_CheckDma0SourceAddress(u32 ch, u32 a, u32 b, u32 mode) {
    u32 ra;
    u32 rb;
    if (ch != 0) {
        return;
    }
    ra = a & 0xff000000;
    if (mode != 0) {
        if (mode == 0x800000) {
            a -= b;
        }
    } else {
        a += b;
    }
    rb = a & 0xff000000;
    if (ra == 0x4000000 || ra >= 0x8000000 || rb == 0x4000000 || rb >= 0x8000000) {
        OS_Terminate();
    }
}
