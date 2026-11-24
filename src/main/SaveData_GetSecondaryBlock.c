#include "types.h"
extern u8 gSecondarySaveBlock[];
u8 *SaveData_GetSecondaryBlock(void)
{
    return gSecondarySaveBlock;
}
