#include "obj_window.h"

void Obj_FlipListFramePieceHorizontal(ObjListWindow *listWindow, s32 framePieceIndex)
{
    ObjWindowFramePiece *framePiece = &listWindow->base.framePieces[framePieceIndex];
    s32 swapTemp;
    swapTemp = framePiece->textureU[0];
    framePiece->textureU[0] = framePiece->textureU[3];
    framePiece->textureU[3] = swapTemp;
    swapTemp = framePiece->textureU[1];
    framePiece->textureU[1] = framePiece->textureU[2];
    framePiece->textureU[2] = swapTemp;
    framePiece->textureU[0] -= 0x1000;
    framePiece->textureU[1] -= 0x1000;
    if (framePieceIndex == 1 || framePieceIndex == 4 || framePieceIndex == 7) return;
    framePiece->textureU[2] -= 0x1000;
    framePiece->textureU[3] -= 0x1000;
}
