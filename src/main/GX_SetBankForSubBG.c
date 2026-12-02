#include "types.h"
extern u16 gGXState[];
extern void GX_VRAMCNT_SetLCDC_(u32);
void GX_SetBankForSubBG(s32 bankMask) {
    gGXState[0] = ~bankMask & (gGXState[0] | gGXState[9]);
    gGXState[9] = bankMask;
    if (bankMask > 0x80) goto hi;
    if (bankMask >= 0x80) goto L80;
    if (bankMask > 4) goto end;
    if (bankMask < 0) goto end;
    switch (bankMask) { case 0: goto end; }
    switch (bankMask) { case 4: goto L4; }
    goto end;
hi:
    switch (bankMask) { case 0x180: goto L180; }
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
