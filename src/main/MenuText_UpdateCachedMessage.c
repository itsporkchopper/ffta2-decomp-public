#include "types.h"
typedef struct { u16 x, y; u32 f4, textData, fc, f10, f14, f18; u16 messageId, h1e; u32 f20, f24; } S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Obj_DestroyById(s32 *p);
extern void Msg_GetString(u32 a, void *b, void *c);
extern s32 Obj_CreateTileText(S *s);
void MenuText_UpdateCachedMessage(s32 *textObjectId, u16 messageId, u16 x, u16 y, u32 e, u16 *cachedMessageId, u32 f)
{
    S textParams;
    if (cachedMessageId != 0) {
        if (*cachedMessageId == messageId) {
            return;
        }
        *cachedMessageId = messageId;
    }
    if (*textObjectId != -1) {
        Obj_DestroyById(textObjectId);
    }
    if (*textObjectId != -1) {
        return;
    }
    MI_CpuFill8(&textParams, 0, 0x28);
    textParams.f18 = 1;
    textParams.f10 = 0;
    Msg_GetString(messageId, &textParams.textData, &textParams.f14);
    textParams.x = x;
    textParams.y = y;
    textParams.f10 = f;
    textParams.messageId = messageId;
    textParams.f18 = e;
    *textObjectId = Obj_CreateTileText(&textParams);
}
