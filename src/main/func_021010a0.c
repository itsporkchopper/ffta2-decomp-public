#include "types.h"

#pragma opt_propagation off

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern s32 data_0213210c;
extern s32 data_02132110[];
extern E14 data_02132164[];
extern s32 data_02132108;
extern s32 data_02132104;
extern s32 func_0201db30(s32, s32, s32, s32);

void func_021010a0(void)
{
    s32 i = data_02132110[data_0213210c];
    E14 *e = &data_02132164[i];
    if (e->f4 != 0) {
        data_02132108 = func_0201db30(e->f0, e->f4, e->fc, e->f10);
    }
    data_02132104 = 0;
}
