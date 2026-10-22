#include "types.h"

typedef struct { u8 p[0x10]; s32 f10; } G;
extern G data_ov013_021381e0;
extern u8 data_ov013_0213d18e;

extern s32 func_ov013_02135678(void);
extern void func_ov013_02135cc0(void);
extern void func_ov013_02132fdc(s32 a);

s32 func_ov013_021334c4(void)
{
    s32 r = 0;
    if (data_ov013_021381e0.f10 == 0) {
        if (func_ov013_02135678() == 0xc) {
            data_ov013_0213d18e = 4;
            r = 1;
        }
        if (func_ov013_02135678() == 0x14) {
            data_ov013_0213d18e = 5;
            r = 1;
        }
        func_ov013_02135678();
        func_ov013_02135678();
    }
    func_ov013_02135cc0();
    func_ov013_02132fdc(0);
    return r;
}
