#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForSubBG(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[9]);
    gGXState[9] = m;
    if (m > 0x80) goto hi;
    if (m >= 0x80) goto L80;
    if (m > 4) goto end;
    if (m < 0) goto end;
    switch (m) { case 0: goto end; }
    switch (m) { case 4: goto L4; }
    goto end;
hi:
    switch (m) { case 0x180: goto L180; }
    goto end;
L4:
    *(vu8 *)0x04000242 = 0x84;
    goto end;
L180:
    *(vu8 *)0x04000249 = 0x81;
L80:
    *(vu8 *)0x04000248 = 0x81;
end:
    GX_VRAMCNT_SetLCDC_(gGXState[0]);
}
