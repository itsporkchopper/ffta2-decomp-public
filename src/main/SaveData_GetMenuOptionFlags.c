#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
u32 SaveData_GetMenuOptionFlags(void) {
    return (u32)&SaveData_GetMetadata()->menuOptionFlags;
}
