#include "types.h"
extern void *data_0212eec8;
extern void *func_0201f134();
extern void func_02009594();
extern void func_02091340();
extern s32 func_0201f53c();
extern void func_02091324();
void func_02090fb8(void)
{
    if (data_0212eec8 != 0) return;
    data_0212eec8 = func_0201f134(2, 0x49c, 2, 1);
    func_02009594(data_0212eec8, 0, 0x49c);
    func_02091340();
    func_02091324(func_0201f53c());
}
