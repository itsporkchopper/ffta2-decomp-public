#include "efx_load_request.h"
extern void Mem_FreeThunk(u32 ptr);
void EfxLoadRequest_Reset(EfxLoadRequest *request)
{
    if (request == 0) return;
    request->inUse = 0;
    request->fileEntry = 0;
    if (request->buffer != 0) Mem_FreeThunk((u32)request->buffer);
    request->buffer = 0;
    request->sizeBytes = 0;
}
