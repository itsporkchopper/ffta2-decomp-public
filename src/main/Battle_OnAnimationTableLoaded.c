#include "types.h"
extern void SpriteResource_DecodeAnimationTable(void *a, void *b);
extern void Mem_Free(void *p);
typedef struct { u8 pad[0x14]; void *data; u8 pad2[0xc]; void *battleContext; } O;
void Battle_OnAnimationTableLoaded(O *request)
{
    SpriteResource_DecodeAnimationTable(request->battleContext, request->data);
    Mem_Free(request->data);
    request->data = 0;
}
