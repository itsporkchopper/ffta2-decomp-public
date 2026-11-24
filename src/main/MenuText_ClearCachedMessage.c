#include "types.h"

extern void Obj_DestroyById(void *p);

void MenuText_ClearCachedMessage(void *textObjectId, u16 *cachedMessageId)
{
    Obj_DestroyById(textObjectId);
    *cachedMessageId = 0xffff;
}
