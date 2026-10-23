#include "types.h"
extern u8 data_02131130[];
extern u8 data_0213111c[];
extern u8 data_02131104[];
extern void func_02009594(void *p, s32 v, s32 n);
void func_020bd45c(void)
{
    func_02009594(data_02131130, 0, 0x34);
    func_02009594(data_0213111c, 0, 0x14);
    func_02009594(data_02131104, 0, 8);
}
