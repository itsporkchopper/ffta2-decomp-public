#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 data_0211b984;
extern u16 data_02118878[];
extern s32 func_02004390(void);
void func_02006190(void)
{
    s32 v = func_02004390();
    data_0211e91c.fc = v;
    data_0211e91c.f8 = data_02118878[v >> 4] << 12;
}
