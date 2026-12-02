#include "types.h"
extern s32 EfxPool_CreateInstanceFromHandle(u32 handle);
s32 EfxPool_CreateInstanceFromHandleThunk(u32 handle)
{
    return EfxPool_CreateInstanceFromHandle(handle);
}
