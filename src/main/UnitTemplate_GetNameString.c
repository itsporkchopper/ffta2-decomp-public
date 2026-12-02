#include "unit_data.h"
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
u32 UnitTemplate_GetNameString(s32 templateId) {
    UnitTemplateData *templateData = UnitTemplate_GetData(templateId);
    if (templateData == 0) return 0;
    return Msg_GetString(templateData->nameMessageId, 0, 0);
}
