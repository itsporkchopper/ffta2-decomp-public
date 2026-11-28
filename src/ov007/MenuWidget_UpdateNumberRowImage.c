#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void UiImage_SetTextureRectIndex(void *, int);

void MenuWidget_UpdateNumberRowImage(u8 *numberRow, u32 imageOffset)
{
    if (numberRow == 0) {
        return;
    }
    if (numberRow[0x7c] != 7) {
        return;
    }
    numberRow[0x85] = imageOffset;
    UiImage_SetTextureRectIndex(UiElement_FindById(numberRow + 0x24, 5), (u8)(imageOffset + 0x20));
}
