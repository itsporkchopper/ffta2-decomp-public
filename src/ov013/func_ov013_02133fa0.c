#include "types.h"

typedef struct { u8 p0[0x10]; s32 f10; u8 p14[8]; s32 f1c; } G;
extern G data_ov013_021381e0;
extern s32 data_ov013_02138208;
extern s32 data_ov013_02138204;
extern s32 data_ov013_0213d14c;
extern s32 data_ov013_0213d168;

extern s32 func_ov013_02135668(void);
extern void func_ov013_02133c68(void);

void func_ov013_02133fa0(void)
{
    s32 r = func_ov013_02135668();
    data_ov013_02138208 = r;
    if (r == 3 || (r == 2 && data_ov013_0213d14c == 0)) {
        data_ov013_0213d168 = 1;
    } else {
        data_ov013_0213d168 = 0;
    }
    func_ov013_02133c68();
    if (data_ov013_02138204 == data_ov013_021381e0.f1c) {
        data_ov013_021381e0.f10++;
    }
}
