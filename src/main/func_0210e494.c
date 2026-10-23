#include "types.h"

typedef struct { u8 pad[0x2c]; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; } G;
extern G data_02132634;
extern void func_020a1b3c(u32 a);
extern void func_0210e378(void);
extern void func_021013f4(void);

void func_0210e494(void)
{
    func_020a1b3c(4);
    data_02132634.f2c = 0;
    data_02132634.f3c = 0;
    data_02132634.f38 = 1;
    data_02132634.f34 = 0;
    func_0210e378();
    func_021013f4();
}
