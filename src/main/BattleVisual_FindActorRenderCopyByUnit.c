#include "types.h"

typedef struct ActorRenderCopyCursorAccess { struct ActorRenderCopyCursorAccess *next; u8 pad[0x68]; u32 unit; } ActorRenderCopyCursorAccess;

ActorRenderCopyCursorAccess *BattleVisual_FindActorRenderCopyByUnit(ActorRenderCopyCursorAccess *copyCursor, u32 unit) {
    copyCursor = copyCursor->next;
    goto cond;
body:
    if (copyCursor->unit == unit) return copyCursor;
    copyCursor = copyCursor->next;
cond:
    if (copyCursor != 0) goto body;
    return 0;
}
