#include "types.h"

typedef struct {
    u16 h[3];
} S;

extern S data_ov008_02139b60;
extern void func_020f1358(u32 a, s32 b);

void func_ov008_02138114(void)
{
    if (data_ov008_02139b60.h[0] != 0) {
        func_020f1358(data_ov008_02139b60.h[0], -1);
    }
    if (data_ov008_02139b60.h[1] != 0) {
        func_020f1358(data_ov008_02139b60.h[1], -1);
    }
    if (data_ov008_02139b60.h[2] != 0) {
        func_020f1358(data_ov008_02139b60.h[2], -1);
    }
}
