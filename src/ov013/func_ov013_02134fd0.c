#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u8 pa[0x2c]; u16 f36; u16 f38; u8 p3a[2]; u32 f3c; u8 p40[3]; u8 f43; } A;
extern u32 data_ov013_0213d200;
extern u8 data_ov013_0213e4a0[];
extern u32 data_ov013_0213e580[];
extern void (*data_ov013_0213e464)(void *);
extern u16 data_ov013_0213e460;
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02134f04(void);
extern s32 func_ov013_02135124(void);
extern void func_02007b44(void *p, s32 n);

static inline s32 chk(A *a)
{
    if (a->f36 >= 0x10) {
        if (a->f38 == 1) return 1;
    }
    return 0;
}

void func_ov013_02134fd0(A *a)
{
    if (a->f2 != 0) {
        func_ov013_02134a14(a->f2);
        func_ov013_02134a04(9);
        return;
    }
    if (data_ov013_0213d200 != 2) {
        if (func_ov013_02135124() != 0) return;
        func_ov013_02134a04(9);
        return;
    }
    switch (a->f8) {
    case 3:
        return;
    case 4:
        break;
    case 5: {
        s32 ok;
        func_02007b44(data_ov013_0213e4a0, 0xc0);
        ok = 0; if (a->f36 >= 0x10) { ok = (a->f38 == 1); }
        if (ok) {
            if (a->f3c == data_ov013_0213e580[2]) {
                switch (a->f43 & 3) { case 1: {
                    if (data_ov013_0213e464 != 0) data_ov013_0213e464(data_ov013_0213e4a0);
                    if (data_ov013_0213e460 != 0) {
                        if (func_ov013_02135124() != 0) return;
                        func_ov013_02134a04(9);
                        return;
                    }
                }}
            }
        }
        break;
    }
    }
    if (func_ov013_02134f04() != 0) return;
    func_ov013_02134a04(9);
}
