#include "obj_window.h"

void Obj_FlipListFramePieceVertical(ObjListWindow *listWindow, s32 framePieceIndex)
{
    ObjWindowFramePiece *framePiece = &listWindow->base.framePieces[framePieceIndex];
    s32 swapTemp;
    swapTemp = framePiece->textureV[0];
    framePiece->textureV[0] = framePiece->textureV[1];
    framePiece->textureV[1] = swapTemp;
    swapTemp = framePiece->textureV[2];
    framePiece->textureV[2] = framePiece->textureV[3];
    framePiece->textureV[3] = swapTemp;
    framePiece->textureV[0] -= 0x1000;
    framePiece->textureV[3] -= 0x1000;
    if (framePieceIndex != 3 && framePieceIndex != 4 && framePieceIndex != 5) goto go;
    return;
go:
    framePiece->textureV[1] -= 0x1000;
    framePiece->textureV[2] -= 0x1000;
}
