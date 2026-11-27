#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E gEfxFirstLoadRequestInUse[];
extern E gEfxFirstLoadRequestFileEntry[];
extern void FileEntry_Close(u32 a);
extern void EfxLoadRequest_Reset(E *e);
void Efx_CancelLoadRequest(u32 requestIndex)
{
    if (gEfxFirstLoadRequestFileEntry[requestIndex].a != 0) FileEntry_Close(gEfxFirstLoadRequestFileEntry[requestIndex].a);
    EfxLoadRequest_Reset(&gEfxFirstLoadRequestInUse[requestIndex]);
}
