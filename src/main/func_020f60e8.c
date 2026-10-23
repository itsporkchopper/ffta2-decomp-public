#include "types.h"
typedef struct { u8 pad[0x3390]; u16 lo : 13; u16 a : 1; u16 b : 1; u16 c : 1; } S;
extern S *func_02083330();
void func_020f60e8(void)
{
    func_02083330()->b = 0;
}
