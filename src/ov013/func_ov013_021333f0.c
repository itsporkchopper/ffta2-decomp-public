#include "types.h"

typedef struct { u8 p0[6]; s16 f6; } G;
extern G data_ov013_021381e0;
extern s32 data_ov013_0213d168;
extern s32 data_ov013_0213d16c;
extern u8 data_ov013_0213c24c[];

extern s32 func_ov013_02135668(void);
extern void func_ov013_021350f8(void);
extern void func_ov013_02135cc0(void);
extern void func_ov013_02132fdc(s32 a);
extern void func_ov013_02135bac(s32 a, void *b);

#pragma opt_propagation off
s32 func_ov013_021333f0(s32 a)
{
    if (data_ov013_021381e0.f6 < a) {
        s32 t = data_ov013_0213d168;
        data_ov013_021381e0.f6++;
        if (t != 0) return 0;
    }
    if (data_ov013_0213d168 != 0) {
        if (func_ov013_02135668() == 2) func_ov013_021350f8();
fin:
        func_ov013_02135cc0();
        func_ov013_02132fdc(0);
        return 0;
    }
    if (func_ov013_02135668() == 2) {
        func_ov013_021350f8();
        return 1;
    }
    if (func_ov013_02135668() == 1) {
        s32 i = data_ov013_0213d16c;
        if (i < 0) goto fin;
        func_ov013_02135bac(5, data_ov013_0213c24c + i * 0xc0);
        func_ov013_02132fdc(2);
        return 1;
    }
    return 0;
}
