#include "types.h"

extern void Msg_GetString(s32 a, s32 *b, s32 *c);
extern s32 Msg_MeasureMaxLineWidth(s32 a, s32 b);
extern void Text_SetLineListEntry(void *a, void *b, s32 c, s32 d, s32 e, s32 f);

void Text_SetLineListEntryFromMessage(void *a, void *b, s32 c, s32 d)
{
    s32 x;
    s32 y;
    s32 z;
    Msg_GetString(c, &x, &y);
    z = Msg_MeasureMaxLineWidth(c, y);
    Text_SetLineListEntry(a, b, x, y, d, z);
}
