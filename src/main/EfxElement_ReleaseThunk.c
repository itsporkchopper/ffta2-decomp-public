#include "types.h"
extern void EfxElement_Release();
void EfxElement_ReleaseThunk() { EfxElement_Release(); }
