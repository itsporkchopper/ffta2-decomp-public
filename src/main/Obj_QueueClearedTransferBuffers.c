#include "obj_window.h"
extern void *Mem_AllocByCategory(u32 signedSize, s32 category);
extern void MI_CpuFill8(void *a, s32 b, u32 c);
extern void TransferQueue_PushAndFree(s32 transferKind, u32 destination, void *sourceBuffer, u32 byteCount);
void Obj_QueueClearedTransferBuffers(ObjTileText *tileTextObject)
{
    s32 i;
    s32 transferKind;
    void *clearedBuffer;
    switch (tileTextObject->subBgLayer) {
    case 0: transferKind = 0x18; break;
    case 1: transferKind = 0x19; break;
    case 2: transferKind = 0x1a; break;
    case 3: transferKind = 0x1b; break;
    }
    i = 0;
    goto cond;
body:
    clearedBuffer = Mem_AllocByCategory(tileTextObject->rowTileCount << 1, 0);
    MI_CpuFill8(clearedBuffer, 0, tileTextObject->rowTileCount << 1);
    TransferQueue_PushAndFree(transferKind, tileTextObject->tilemapTransferOffsets[i], clearedBuffer, tileTextObject->rowTileCount << 1);
    i++;
cond:
    if (i < tileTextObject->lineCount) goto body;
}
