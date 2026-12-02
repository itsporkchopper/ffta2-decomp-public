#include "unit_data.h"

UnitTemplateData *UnitTemplate_GetData(s32 idx)
{
    UnitTemplateData *t = SystemData_GetTable(SYSTEM_DATA_UNIT_TEMPLATE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 113) {
        idx = 113;
    }
    return &t[idx];
}
