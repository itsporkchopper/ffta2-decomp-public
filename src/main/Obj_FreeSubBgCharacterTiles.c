#include "obj_window.h"
extern void *Mem_AllocByCategory(u32 signedSize, s32 category);
extern void MI_CpuFill8(void *a, s32 b, u32 c);
extern void TransferQueue_PushAndFree(s32 transferKind, u32 destination, void *sourceBuffer, u32 byteCount);
extern void SubBgChar_FreeTiles(s32 bgIndex, u32 tileIndex);
void Obj_FreeSubBgCharacterTiles(ObjTileText *tileTextObject, s32 clearBeforeFree)
{
    s32 i;
    s32 transferKind;
    void *clearedBuffer;
    i = 0;
    goto cond;
body:
    {
        if (clearBeforeFree != 0) {
            clearedBuffer = Mem_AllocByCategory(tileTextObject->rowTileCount << 5, 0);
            MI_CpuFill8(clearedBuffer, 0, tileTextObject->rowTileCount << 5);
            switch (tileTextObject->subBgLayer) {
            case 0: transferKind = 0x14; break;
            case 1: transferKind = 0x15; break;
            case 2: transferKind = 0x16; break;
            case 3: transferKind = 0x17; break;
            }
            TransferQueue_PushAndFree(transferKind, tileTextObject->characterTileIndices[i] << 5, clearedBuffer, tileTextObject->rowTileCount << 5);
        }
        SubBgChar_FreeTiles(tileTextObject->subBgLayer, tileTextObject->characterTileIndices[i]);
    }
    i++;
cond:
    if (i < tileTextObject->lineCount) goto body;
}
