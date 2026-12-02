#include "types.h"

extern s32 Msg_GetEncodedByteLength(s32);
extern s32 Msg_GetString(s32, u8 **, s32);
extern s32 Text_ControlCodeEquals(s32, s32);
extern s32 Text_IsControlCode(s32);

s32 Msg_ContainsChoiceControl(s32 messageId)
{
    u8 *s;
    u32 i;
    u32 n;
    n = Msg_GetEncodedByteLength(messageId);
    Msg_GetString(messageId, &s, 0);
    i = 0;
    goto cond;
body:
    if (Text_ControlCodeEquals(*s, 7) != 0) {
        return 1;
    }
    if (Text_IsControlCode(*s) != 0) {
        i++;
        s++;
    }
    i++;
    s++;
cond:
    if (i < n) goto body;
    return 0;
}
