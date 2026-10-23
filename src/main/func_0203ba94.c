#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c014[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_0201eac8(void);
extern s32 func_0201ead8(void);
extern s32 func_0201eae8(void);
extern s32 func_0201eaf8(void);
s32 func_0203ba94(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c014, &a);
    switch (a) {
    case 0:
        s->f208 = (func_0201ead8() & 2) != 0;
        break;
    case 1:
        s->f208 = (func_0201eac8() & 2) != 0;
        break;
    case 2:
        s->f208 = (func_0201eae8() & 2) != 0;
        break;
    default:
        s->f208 = (func_0201eaf8() & 2) != 0;
        break;
    }
    return 2;
}
