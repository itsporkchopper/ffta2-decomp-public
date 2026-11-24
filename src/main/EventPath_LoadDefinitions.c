#include "types.h"
extern void EventPath_Concatenate();
extern void EventPath_BuildStraight();
void EventPath_LoadDefinitions(u8 *definitions)
{
    s32 i = 0;
    goto cond;
body:
    if (definitions[0] == 0xff) return;
    if ((definitions[0] & 0xe0) != 0) {
        EventPath_Concatenate(definitions[0] & 0xf, definitions[1] & 0xf, (definitions[1] >> 4) & 0xf);
        definitions += 2;
    } else {
        u8 endY = (definitions[2] >> 4) & 0xf;
        EventPath_BuildStraight(definitions[0], definitions[1] & 0xf, (definitions[1] >> 4) & 0xf, definitions[2] & 0xf, endY);
        definitions += 3;
    }
    if (definitions[0] == 0xff) return;
    i++;
cond:
    if (i < 0x22) goto body;
}
