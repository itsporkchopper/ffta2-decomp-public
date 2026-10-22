#include "types.h"

typedef struct {
    u8 pad[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
} S;
extern S *data_ov007_02142960;

u8 func_ov007_02135488(void)
{
    S *p = data_ov007_02142960;
    if (p == 0) {
        return 1;
    }
    if (p->b2 == 0) {
        return 0;
    }
    return p->b1 ? 2 : 1;
}
