#include "types.h"
extern u16 *UnitTemplate_GetData(void);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
u32 UnitTemplate_GetNameString(void) {
    u16 *templateData = UnitTemplate_GetData();
    if (templateData == 0) return 0;
    return Msg_GetString(templateData[8], 0, 0);
}
