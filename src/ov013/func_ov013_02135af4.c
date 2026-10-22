#include "types.h"

typedef struct {
    u32 f0;
    u16 f4;
    u8 pad6[6];
    u16 fc, fe, f10, f12, f14, f16, f18;
    u8 pad1a[0x18];
    u16 f32, f34, f36;
} S;

extern void func_ov013_02134a04(s32 a);
extern s32 func_ov013_02134a38(void);
extern u16 func_ov013_02136a30(void);
extern u32 data_ov013_0213e560;
extern u32 data_ov013_0213e564;
extern u32 data_ov013_0213e57c;
extern S data_ov013_0213e580;

s32 func_ov013_02135af4(u32 a, u16 b, u16 c)
{
    data_ov013_0213e560 = 0x80;
    data_ov013_0213e564 = 0x20;
    data_ov013_0213e57c = a;
    func_ov013_02134a04(3);
    data_ov013_0213e580.fc = b;
    data_ov013_0213e580.f32 = c;
    data_ov013_0213e580.f18 = func_ov013_02136a30();
    data_ov013_0213e580.f34 = 0x1c;
    data_ov013_0213e580.f36 = 0xc;
    data_ov013_0213e580.f10 = 1;
    data_ov013_0213e580.f16 = 0;
    data_ov013_0213e580.f12 = 0;
    data_ov013_0213e580.fe = 1;
    data_ov013_0213e580.f14 = (a == 2) ? 1 : 0;
    switch (a) {
    case 0:
    case 2:
    case 4:
        return func_ov013_02134a38();
    }
    return 0;
}
