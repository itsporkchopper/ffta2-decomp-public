#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298dc[];
extern E data_021298e8[];
extern void FileEntry_Close(u32 a);
extern void EfxLoadRequest_Reset(E *e);
void Efx_CancelLoadRequest(u32 requestIndex)
{
    if (data_021298e8[requestIndex].a != 0) FileEntry_Close(data_021298e8[requestIndex].a);
    EfxLoadRequest_Reset(&data_021298dc[requestIndex]);
}
