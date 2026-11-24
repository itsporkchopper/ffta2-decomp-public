#include "types.h"
extern s16 *SaveData_GetMetadata(void);
void func_02091a4c(s16 a, s16 b)
{
    SaveData_GetMetadata()[0] = a;
    SaveData_GetMetadata()[1] = b;
}
