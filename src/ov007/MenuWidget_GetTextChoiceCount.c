#include "types.h"

typedef struct {
    u8 f[10];
} E;
extern E gMenuWidgetListPresetRecordCountBase[];

u32 MenuWidget_GetTextChoiceCount(u32 i)
{
    if (i >= 6) {
        return 0;
    }
    return gMenuWidgetListPresetRecordCountBase[i].f[0];
}
