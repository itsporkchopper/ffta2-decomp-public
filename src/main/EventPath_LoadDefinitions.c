#include "types.h"
extern void EventPath_Concatenate();
extern void EventPath_BuildStraight();
void EventPath_LoadDefinitions(u8 *p)
{
    s32 i = 0;
    goto cond;
body:
    if (p[0] == 0xff) return;
    if ((p[0] & 0xe0) != 0) {
        EventPath_Concatenate(p[0] & 0xf, p[1] & 0xf, (p[1] >> 4) & 0xf);
        p += 2;
    } else {
        u8 a4 = (p[2] >> 4) & 0xf;
        EventPath_BuildStraight(p[0], p[1] & 0xf, (p[1] >> 4) & 0xf, p[2] & 0xf, a4);
        p += 3;
    }
    if (p[0] == 0xff) return;
    i++;
cond:
    if (i < 0x22) goto body;
}
