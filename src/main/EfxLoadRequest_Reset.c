#include "types.h"
extern void Mem_FreeThunk(u32 p);
typedef struct { u32 used, sizeBytes, buffer, fileEntry; } S;
void EfxLoadRequest_Reset(S *request)
{
    if (request == 0) return;
    request->used = 0;
    request->fileEntry = 0;
    if (request->buffer != 0) Mem_FreeThunk(request->buffer);
    request->buffer = 0;
    request->sizeBytes = 0;
}
