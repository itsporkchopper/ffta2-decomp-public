#include "types.h"

typedef struct {
    u8 f[10];
} E;
extern E gMenuWidgetListPresetFirstRecordType[];
extern u32 MenuWidget_GetTextChoiceCount(u32 i);

u32 MenuWidget_GetListPresetCode(u32 i, u32 j)
{
    if (j >= MenuWidget_GetTextChoiceCount(i)) {
        return 0xb;
    }
    return gMenuWidgetListPresetFirstRecordType[i].f[j];
}
