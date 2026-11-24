#include "types.h"
extern s32 SaveData_GetByteVariable(s32 a);
extern void Text_SetPrimaryArgument(void);
s32 EventScript_ReadSavedByteForText(s32 a)
{
    s32 r = SaveData_GetByteVariable(a);
    Text_SetPrimaryArgument();
    return r;
}
