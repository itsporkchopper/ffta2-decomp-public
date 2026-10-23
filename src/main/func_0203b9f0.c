#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c010[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_0201eac8(void);
extern s32 func_0201ead8(void);
extern s32 func_0201eae8(void);
extern s32 func_0201eaf8(void);
s32 func_0203b9f0(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c010, &a);
    switch (a) {
    case 0:
        s->f208 = (func_0201ead8() & 1) != 0;
        break;
    case 1:
        s->f208 = (func_0201eac8() & 1) != 0;
        break;
    case 2:
        s->f208 = (func_0201eae8() & 1) != 0;
        break;
    default:
        s->f208 = (func_0201eaf8() & 1) != 0;
        break;
    }
    return 2;
}
