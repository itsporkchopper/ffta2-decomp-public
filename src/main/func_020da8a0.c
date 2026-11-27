#include "types.h"

extern void Rand_Init(void);
extern void SaveData_SetMetadataTextFromMessage(void);
extern void SaveData_InitializeMetadataText(void);
extern void func_020ef3f8(void);
extern void func_020e887c(void);
extern void func_020cabcc(void);
extern void func_02106de4(void);

void func_020da8a0(void)
{
    Rand_Init();
    SaveData_SetMetadataTextFromMessage();
    SaveData_InitializeMetadataText();
    func_020ef3f8();
    func_020e887c();
    func_020cabcc();
    func_02106de4();
}
