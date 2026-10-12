#include "types.h"

extern u8 *data_ov006_02136200;
extern void func_02101f00(void *, s32);
extern void func_0210221c(void *, s32, s32);
extern void func_02101ea8(void *, s32);

void func_ov006_02135840(s32 a)
{
    func_02101f00(data_ov006_02136200 + 0x448, a);
    func_0210221c(data_ov006_02136200 + 0x46c, 0, a);
    func_02101ea8(data_ov006_02136200 + 0x558, a);
}
