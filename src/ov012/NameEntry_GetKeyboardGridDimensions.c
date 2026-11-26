#include "types.h"

void NameEntry_GetKeyboardGridDimensions(u8 *keyboard, u32 *outRows, u32 *outColumns)
{
    if (outRows != 0) *outRows = keyboard[0x87];
    if (outColumns != 0) *outColumns = keyboard[0x88];
}
