#include "types.h"

typedef struct { u8 pad[0xec]; s32 ex; s32 ey; } G;
extern G *data_ov003_0213f0a0;
extern void func_ov003_02134c18(s32 *a, s32 *b, s32 *c, s32 *d);

void func_ov003_02134d80(void)
{
    s32 a, b, c, d;
    func_ov003_02134c18(&a, &b, &c, &d);
    if (data_ov003_0213f0a0->ex < a) {
        data_ov003_0213f0a0->ex = a;
    } else if (data_ov003_0213f0a0->ex > b) {
        data_ov003_0213f0a0->ex = b;
    }
    if (data_ov003_0213f0a0->ey < c) {
        data_ov003_0213f0a0->ey = c;
    } else if (data_ov003_0213f0a0->ey > d) {
        data_ov003_0213f0a0->ey = d;
    }
}
