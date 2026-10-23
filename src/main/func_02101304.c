#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void);
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern s32 data_0213210c;
extern s32 data_02132110[];
extern E14 data_02132164[];
extern s32 data_02132108;
extern void func_0201dcb8(s32);
extern void func_020ebc64(void);

void func_02101304(void)
{
    s32 i = data_02132110[data_0213210c];
    E14 *e = &data_02132164[i];
    if (data_02132108 != 0) {
        if (e->f8 != 0) {
            e->f8();
        }
        func_0201dcb8(data_02132108);
        data_02132108 = 0;
    }
    if (i == 3) {
        func_020ebc64();
    }
}
