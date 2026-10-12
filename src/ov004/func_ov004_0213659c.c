#include "types.h"
extern u8 *data_ov004_0213e0c8[];
extern s32 func_0203b6cc(u32 a);
extern void func_0203a800(u32 a);
extern void func_0201f188(void);
extern void func_ov004_0213442c(u32 a);
void func_ov004_0213659c(u32 a)
{
    u8 *p = data_ov004_0213e0c8[2];
    if (p != 0 && *(u32 *)(p + 0x5c) != 0) {
        if (func_0203b6cc(*(u32 *)(p + 0x5c)) == 0) {
            func_0203a800(*(u32 *)(data_ov004_0213e0c8[2] + 0x5c));
            func_0201f188();
            *(u32 *)(data_ov004_0213e0c8[2] + 0x5c) = 0;
        }
    }
    func_ov004_0213442c(a);
}
