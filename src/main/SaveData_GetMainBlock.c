#include "types.h"
extern u8 gMainSaveBlock[];
u8 *SaveData_GetMainBlock(void)
{
    return gMainSaveBlock;
}
