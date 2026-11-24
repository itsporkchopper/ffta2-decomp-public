#include "types.h"
typedef struct { u8 pad[0x3390]; u16 lo : 13; u16 a : 1; u16 b : 1; u16 c : 1; } S;
extern S *SaveData_GetMainBlock();
void func_020f60e8(void)
{
    SaveData_GetMainBlock()->b = 0;
}
