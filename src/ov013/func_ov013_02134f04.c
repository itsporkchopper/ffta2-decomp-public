#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; } S;
extern u16 data_ov013_0213e462;
extern volatile S data_ov013_0213e480;
extern u8 data_ov013_0213e4a0[];
extern void func_ov013_02134fd0(void);
extern void func_ov013_02134a14(s32 a);
extern u32 func_ov013_02136980(void);
extern u16 func_ov013_02136ac0(void);
extern s32 func_ov013_02136e74(void *f);

s32 func_ov013_02134f04(void)
{
    u32 r = func_ov013_02136980();
    s32 q;
    if (r == 0x8000) {
        func_ov013_02134a14(3);
        return 0;
    }
    if (r == 0) {
        func_ov013_02134a14(0x16);
        return 0;
    }
    if (data_ov013_0213e462 == 0) {
        while (1) {
            data_ov013_0213e480.f4++;
            if (data_ov013_0213e480.f4 > 0x10) data_ov013_0213e480.f4 = 1;
            if (r & (1 << (data_ov013_0213e480.f4 - 1))) { goto dn; }
            else { r = r; }
        }
        dn: ;
    } else {
        data_ov013_0213e480.f4 = data_ov013_0213e462;
    }
    data_ov013_0213e480.f6 = func_ov013_02136ac0();
    data_ov013_0213e480.f0 = (u32)data_ov013_0213e4a0;
    q = func_ov013_02136e74(func_ov013_02134fd0);
    if (q == 2) return 1;
    func_ov013_02134a14(q);
    return 0;
}
