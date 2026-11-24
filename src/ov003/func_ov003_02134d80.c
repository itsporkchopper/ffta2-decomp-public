#include "types.h"

typedef struct { u8 pad[0xec]; s32 ex; s32 ey; } G;
extern G *gWorldMap;
extern void func_ov003_02134c18(s32 *a, s32 *b, s32 *c, s32 *d);

void func_ov003_02134d80(void)
{
    s32 a, b, c, d;
    func_ov003_02134c18(&a, &b, &c, &d);
    if (gWorldMap->ex < a) {
        gWorldMap->ex = a;
    } else if (gWorldMap->ex > b) {
        gWorldMap->ex = b;
    }
    if (gWorldMap->ey < c) {
        gWorldMap->ey = c;
    } else if (gWorldMap->ey > d) {
        gWorldMap->ey = d;
    }
}
