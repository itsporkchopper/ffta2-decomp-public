#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; u16 f8; u16 fa; u16 fc; } S;
extern u32 data_ov013_0213e464;
extern u16 data_ov013_0213e462;
extern S data_ov013_0213e480;
extern u16 data_ov013_0213e460;
extern void func_ov013_02134a04(s32 a);
extern s32 func_ov013_02134f04(void);

s32 func_ov013_02134e80(u32 a, u16 *b, u16 c)
{
    func_ov013_02134a04(2);
    data_ov013_0213e464 = a;
    data_ov013_0213e462 = c;
    data_ov013_0213e480.f4 = 0;
    data_ov013_0213e460 = 0;
    data_ov013_0213e480.fc = b[2];
    data_ov013_0213e480.fa = b[1];
    data_ov013_0213e480.f8 = b[0];
    if (func_ov013_02134f04() != 0) return 1;
    func_ov013_02134a04(9);
    return 0;
}
